#pragma once 

#include "Dataset.hpp"
#include "Index.hpp"

class IndexBuilder{
public:
	static void build(const Dataset& dataset, Index& index);
};
