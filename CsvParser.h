#pragma once

#include <string>
#include <vector>

/// Pure tokenization / quoting / escaping logic
class CsvParser {
public:
	/// Split each CSV line into a vector of fields, handling quoted commas
	static std::vector<std::vector<std::string>>
		parseLines(const std::vector<std::string>& lines);

	/// Join rows of fields back into properly©\escaped CSV lines
	static std::vector<std::string>
		toLines(const std::vector<std::vector<std::string>>& rows);
};
