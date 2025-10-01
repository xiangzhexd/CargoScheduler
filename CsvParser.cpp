#include "CsvParser.h"
#include <sstream>

std::vector<std::vector<std::string>>
CsvParser::parseLines(const std::vector<std::string>& lines) {
    std::vector<std::vector<std::string>> allRows;
    allRows.reserve(lines.size());

    for (const auto& line : lines) {
        std::vector<std::string> row;
        std::string field;
        bool inQuotes = false;

        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];

            if (c == '"' && (i + 1 == line.size() || line[i + 1] != '"')) {
                // toggle quote state
                inQuotes = !inQuotes;
            }
            else if (c == '"' && line[i + 1] == '"') {
                // double-quote escape -> emit one quote
                field += '"';
                ++i;
            }
            else if (c == ',' && !inQuotes) {
                // field break
                row.push_back(std::move(field));
                field.clear();
            }
            else {
                field += c;
            }
        }
        // push last field
        row.push_back(std::move(field));
        allRows.push_back(std::move(row));
    }

    return allRows;
}

std::vector<std::string>
CsvParser::toLines(const std::vector<std::vector<std::string>>& rows) {
    std::vector<std::string> lines;
    lines.reserve(rows.size());

    for (const auto& row : rows) {
        std::ostringstream oss;
        bool first = true;
        for (const auto& field : row) {
            if (!first) oss << ',';
            first = false;

            bool needQuotes = field.find_first_of(",\"") != std::string::npos;
            if (needQuotes) {
                oss << '"';
                for (char c : field) {
                    if (c == '"') oss << "\"\"";
                    else           oss << c;
                }
                oss << '"';
            }
            else {
                oss << field;
            }
        }
        lines.push_back(oss.str());
    }

    return lines;
}
