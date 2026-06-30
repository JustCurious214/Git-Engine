#pragma once
	#include <filesystem>
	#include<string>

namespace minigit
	{
	class Storage
		{

		public : 
			bool createDirectory(const std::filesystem::path& path);
			bool writeFile(const std::filesystem::path& path,
                       const std::string& content);
        bool exists(const std::filesystem::path& path);
	bool writeBinary(const std::filesystem::path& path,
                 const std::string& data);

bool readBinary(const std::filesystem::path& path,
                std::string& data);

bool createFile(const std::filesystem::path& path);
bool readFile(const std::filesystem::path& path,
              std::string& content);

		};


	}
