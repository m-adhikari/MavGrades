#pragma once 

#include "Dataset.hpp"

#include <unordered_map>
#include <vector>
#include <string>

class Index{
private:
	using IndexMap = std::unordered_map<std::string, std::vector<RecordID>>;
	
	IndexMap subjectIndex;
	IndexMap courseIndex;

	static const std::vector<RecordID>& lookup(
		const IndexMap& index,
		const std::string& key
	);

public:
	void addSubject(const std::string& subject, RecordID id);

	void addCourse(const std::string& course, RecordID id);

	const std::vector<RecordID>& getBySubject(const std::string& subject) const;

	const std::vector<RecordID>& getByCourse(const std::string& course) const;

	void clear();
};
