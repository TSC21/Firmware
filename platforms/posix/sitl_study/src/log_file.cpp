#include "log_file.hpp"

#include <fstream>
#include <iterator>

const char *LogFile::read()
{
	std::ifstream file{_path, std::ios::binary};
	file.seekg(static_cast<std::streamoff>(_position));
	_text.assign(std::istreambuf_iterator<char>{file}, {});
	_text.resize(_text.rfind('\n') == std::string::npos ? 0 : _text.rfind('\n') + 1); // the rest of the line comes later
	_position += _text.size();
	return _text.c_str();
}

std::string LogFile::find_error() const
{
	std::ifstream file{_path};

	for (std::string line; std::getline(file, line);) {
		if (line.rfind("ERROR", 0) == 0) {
			return line;
		}
	}

	return "";
}
