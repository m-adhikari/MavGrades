#include "Index.hpp"

void Index::addSubject(const std::string& subject, RecordID id){
	subjectIndex[subject].push_back(id);
}

void Index::addCourse(const std::string& course, RecordID id){
	courseIndex[course].push_back(id);
}

const std::vector<RecordID>& Index::lookup(
	const IndexMap& index,
	const std::string& key
){
	static const std::vector<RecordID> empty;

	auto it = index.find(key);

	if(it == index.end()) return empty;

	return it -> second;
}

const std::vector<RecordID>& Index::getBySubject(const std::string& subject) const{
	return lookup(subjectIndex, subject);
}


const std::vector<RecordID>& Index::getByCourse(const std::string& course) const{
	return lookup(courseIndex, course);
}

void Index::clear() {
	subjectIndex.clear();
	courseIndex.clear();
}
