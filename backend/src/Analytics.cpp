#include "Analytics.hpp"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <charconv>
#include <stdexcept>

namespace{

	struct Aggregate{
		double points = 0.0;
		std::size_t students = 0;
		std::size_t sections = 0;

		double gpa() const{
			return points / students;
		}
	};

	std::size_t gradeCount(const nlohmann::json& grades, const char* grade){
		if (!grades.contains(grade)) return 0;
		const auto& value = grades.at(grade);
		if (value.is_number_unsigned()) return value.get<std::size_t>();
		if (value.is_number_integer() && value.get<std::int64_t>() >= 0)
			return value.get<std::size_t>();
		if (value.is_string()){
			const auto& text = value.get_ref<const std::string&>();
			std::size_t count = 0;
			const auto parsed = std::from_chars(text.data(), text.data() + text.size(), count);
			if (parsed.ec == std::errc{} && parsed.ptr == text.data() + text.size())
				return count;
		}
		throw std::runtime_error(std::string("Invalid grade count for ") + grade);
	}

	void accumulate(Aggregate& result, const Record& record){

		const auto& grades = record.at("grades");

		std::size_t a = gradeCount(grades, "A");
		std::size_t b = gradeCount(grades, "B");
		std::size_t c = gradeCount(grades, "C");
		std::size_t d = gradeCount(grades, "D");
		std::size_t f = gradeCount(grades, "F");

		std::size_t total = a + b + c + d + f;

		if (total == 0)
			return;

		result.points += 4.0 * a + 3.0 * b + 2.0 * c + d;
		result.students += total;
		result.sections++;
	}

	int getYear(const Record& record){

		const auto& year = record.at("year");

		if (year.is_string())
			return std::stoi(year.get<std::string>());

		return year.get<int>();
	}

	std::string getCourse(const Record& record){

		std::string subject =
			record.at("subject_id").get<std::string>();

		const auto& number = record.at("course_number");

		return subject + " " +
			(number.is_string()
			 ? number.get<std::string>()
			 : number.dump());
	}

	std::unordered_set<std::string> getInstructors(
			const Record& record
			){
		std::unordered_set<std::string> instructors;

		for (int i = 1; i <= 5; i++){

			std::string key = "instructor" + std::to_string(i);

			if (!record.contains(key) || !record[key].is_string())
				continue;

			std::string name = record[key].get<std::string>();

			if (!name.empty())
				instructors.insert(name);
		}

		return instructors;
	}

	std::vector<RankingResult> makeRanking(
			const std::unordered_map<std::string, Aggregate>& groups,
			RankOrder order,
			std::size_t limit
			){
		std::vector<RankingResult> results;

		for (const auto& [name, stats] : groups){

			if (stats.students == 0)
				continue;

			results.push_back({
					name,
					stats.gpa(),
					stats.students,
					stats.sections
					});
		}

		std::sort(
				results.begin(),
				results.end(),
				[order](const RankingResult& a,
					const RankingResult& b){

				if (a.gpa == b.gpa)
				return a.name < b.name;

				if (order == RankOrder::Ascending)
				return a.gpa < b.gpa;

				return a.gpa > b.gpa;
				}
			 );

		if (results.size() > limit)
			results.resize(limit);

		return results;
	}

}

Analytics::Analytics(
		const Dataset& dataset,
		const Index& index
		) : dataset(dataset), index(index){}


std::vector<RankingResult> Analytics::rankProfessors(
		const std::string& course,
		RankOrder order,
		int year,
		std::size_t limit
		) const{

	std::unordered_map<std::string, Aggregate> groups;

	const auto& ids = index.getByCourse(course);

	for (RecordID id : ids){

		const Record& record = dataset.get(id);

		if (year != 0 && getYear(record) != year)
			continue;

		for (const auto& name : getInstructors(record)){
			accumulate(groups[name], record);
		}
	}

	return makeRanking(groups, order, limit);
}


std::vector<RankingResult> Analytics::rankCourses(
		const std::string& subject,
		RankOrder order,
		int year,
		std::size_t limit
		) const{

	std::unordered_map<std::string, Aggregate> groups;

	const auto& ids = index.getBySubject(subject);

	for (RecordID id : ids){

		const Record& record = dataset.get(id);

		if (year != 0 && getYear(record) != year)
			continue;

		std::string course = getCourse(record);

		accumulate(groups[course], record);
	}

	return makeRanking(groups, order, limit);
}

std::vector<TrendResult> Analytics::professorTrend(
		const std::string& course,
		const std::string& instructor
		) const{

	std::map<int, Aggregate> groups;

	const auto& ids = index.getByCourse(course);

	for (RecordID id : ids){

		const Record& record = dataset.get(id);

		auto instructors = getInstructors(record);

		if (instructors.find(instructor) == instructors.end())
			continue;

		int year = getYear(record);

		accumulate(groups[year], record);
	}

	std::vector<TrendResult> results;

	for (const auto& [year, stats] : groups){

		if (stats.students == 0)
			continue;

		results.push_back({
				year,
				stats.gpa(),
				stats.students,
				stats.sections
				});
	}

	return results;
}
