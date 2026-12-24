#include "Dataset.hpp"

#include <fstream>
#include <stdexcept>
#include <limits>
#include <utility>

void Dataset::load(const std::string& filename){
	std::ifstream file(filename);

	if(!file.is_open()){
		throw std::runtime_error("Couldn't open file: " + filename);
	}

	nlohmann::json data;
	file >> data;

	if(!data.is_array()){
		throw std::runtime_error("Expected a top-level JSON array");
	}

	std::vector<Record> loaded;
	for(auto& group : data){
		if(!group.is_array()){
			throw std::runtime_error("Expected nested array");
		}
		for(auto& record : group){
			if(loaded.size() > std::numeric_limits<RecordID>::max()){
				throw std::runtime_error("Too many records");
			}
			loaded.push_back(std::move(record));
		}
	}
	
	records = std::move(loaded);
}

const Record& Dataset::get(RecordID id) const{
	return records.at(id);
}

std::size_t Dataset::size() const{
	return records.size();
}

bool Dataset::empty() const{
	return records.empty();
}

void Dataset::clear() {
	records.clear();
}
