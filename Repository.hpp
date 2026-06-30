#pragma once
	#include "Storage.hpp"

namespace minigit
	{
class Repository
	{
	public:
		bool init() ; 
		std::string hashObject(const std::string& filename);
		std::string catFile(const std::string& hash);
		std::string writeTree();
		std::string commitTree(const std::string& treeHash,

                       const std::string& message);
			std::string getHeadCommit();
			bool updateHead(const std::string& commitHash);
				//to get the details of parent commit
				//for log function
	std::string getParentCommit(const std::string& commitHash);
	std::string getCommitMessage(const std::string& commitHash);
	void log();
	std::string commit(const std::string& message) ;
	bool createBranch(const std::string& branchName) ;
	bool checkout(const std::string& branchName) ;
private:
	Storage storage ;
	std::string buildTree(const std::filesystem::path& directory);
	
	} ; 

}
