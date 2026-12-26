#pragma once

#include "Dataset.hpp"
#include "Index.hpp"

#include <string>
#include <vector>
#include <cstddef>

enum class RankOrder{
	Ascending, 
	Descending
};

struct RankingResult{
	std::string name;
	double gpa;
	std::size_t students;
	std::size_t sections;
};

struct TrendResult{
	int year;
	double gpa;
	std::size_t students;
	std::size_t sections;
};

class Analytics{
private:
	const Dataset& dataset;
	const Index& index;

public:
	Analytics(const Dataset& dataset, const Index& index);

	std::vector<RankingResult> rankProfessors(
		const std::string& course,
		RankOrder order,
		int year = 0,
		std::size_t limit = 10		
	)const;

	
	std::vector<RankingResult> rankCourses(
		const std::string& subject,
		RankOrder order,
		int year = 0,
		std::size_t limit = 10	
	)const;
	
	std::vector<TrendResult> professorTrend(
		const std::string& course,
		const std::string& instructor
	) const;

};
