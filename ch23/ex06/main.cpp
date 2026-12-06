#include <iostream>
#include <regex>
#include <fstream>
#include <string>

enum class Month {
	jan = 1, feb, mar, apr, may, jun, jul, aug, sep, oct, nov, dec
};

bool is_leapyear(int y) {
	return y % 4 == 0;
}

bool is_day(int y, Month m, int d) {
	int days_of_month{};

	switch (m) {
	case Month::jan: case Month::mar: case Month::may: case Month::jul:
	case Month::aug: case Month::oct: case Month::dec:
		days_of_month = 31;
		break;
	case Month::apr: case Month::jun: case Month::sep: case Month::nov:
		days_of_month = 30;
		break;
	case Month::feb:
		days_of_month = (is_leapyear(y) ? 29 : 28);
		break;
	}

	return (d >= 1 && d <= days_of_month);
}

int main() 

try {
	std::ifstream ifs{ "dates.txt" };
	if (!ifs)
		throw std::runtime_error{ "COULDNOT OPEN FILE FOR READING" };

	std::regex date_regex{ 
		R"(^(0?[1-9]|[12][0-9]|3[01])/(0?[1-9]|1[0-2])/(\d{4})$)" 
	};

	size_t num{ 1 };
	for (std::string line; std::getline(ifs, line); ++num) {
		std::smatch matches;

		if (!std::regex_match(line, matches, date_regex))
			continue;

		int day{ std::stoi(matches[1]) };
		int month{ std::stoi(matches[2]) };
		int year{ std::stoi(matches[3]) };

		if (!is_day(year, static_cast<Month>(month), day))
			continue;

		std::cout << num << ": " << matches[0] << '\n';
	}
}
catch (std::exception& e) {
	std::cerr << e.what() << '\n';
	return 1;
}