#include "IndexBuilder.hpp"

#include <string>
#include <unordered_set>

void IndexBuilder::build(const Dataset& dataset, Index& index){
	Index built;

	for(std::size_t i=0; i < dataset.size(); i++){
		RecordID id = static_cast<RecordID>(i);
		const Record& record = dataset.get(id);

		std::string subject = record.at("subject_id").get<std::string>();

		const auto& number = record.at("course_number");

		std::string courseNumber = number.is_string() ? number.get<std::string>() : number.dump();
		
		std::string course = subject + " " + courseNumber;

		built.addSubject(subject, id);
		built.addCourse(course, id);	
	}

	index = std::move(built);
}
