#pragma once 

#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>
#include <nlohmann/json.hpp>

using RecordID = std::uint32_t;
using Record = nlohmann::json;

class Dataset{
private:
	std::vector<Record> records;

public:
	void load(const std::string& filename);
	
	const Record& get(RecordID id) const;
	
	std::size_t size() const;

	bool empty() const;

	void clear();
};
