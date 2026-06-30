#include <sstream>

#include "Repository.hpp"
#include "Blob.hpp"
#include <iostream>
#include "ObjectDatabase.hpp"
#include "Tree.hpp"
#include "Commit.hpp"
namespace minigit
{

bool Repository::init()
{
    if (storage.exists(".mygit"))
    {
        std::cout << "Repository already exists.\n";
        return false;
    }

    storage.createDirectory(".mygit/objects");
    storage.createDirectory(".mygit/refs/heads");

    storage.writeFile(".mygit/HEAD",
                      "ref: refs/heads/main\n");

	storage.writeFile(".mygit/refs/heads/main", "");
    storage.writeFile(".mygit/index", "");

    storage.writeFile(".mygit/config",
                      "[core]\n"
                      "repositoryformatversion = 0\n");

    std::cout << "Initialized empty MiniGit repository.\n";

    return true;
}
std::string Repository::hashObject(const std::string& filename)
{
    std::string content;

    if (!storage.readFile(filename, content))
        return "";

    Blob blob(content);

    ObjectDatabase db;

    return db.store(blob);
}

std::string Repository::catFile(const std::string& hash)
{
    ObjectDatabase db;

    std::string serialized = db.load(hash);

    if(serialized.empty())
        return "";

    size_t pos = serialized.find('\0');

    if(pos == std::string::npos)
        return serialized;      // <-- Tree objects

    return serialized.substr(pos + 1);   // <-- Blob objects
}

	std::string Repository::writeTree()
{
    return buildTree(".");
}

	std::string Repository::buildTree(const std::filesystem::path& directory)
{
    Tree tree;

    for (const auto& entry : std::filesystem::directory_iterator(directory))
{
    if (entry.path().filename() == ".mygit")
        continue;

    if (entry.is_regular_file())
    {
        std::string content;

        if (!storage.readFile(entry.path(), content))
            continue;

        Blob blob(content);

        ObjectDatabase db;

        std::string hash = db.store(blob);

        TreeEntry treeEntry;

        treeEntry.name = entry.path().filename().string();
        treeEntry.hash = hash;
        treeEntry.type = ObjectType::Blob;

        tree.addEntry(treeEntry);
    }
	else if (entry.is_directory())
{
    std::string hash = buildTree(entry.path());

    TreeEntry treeEntry;

    treeEntry.name = entry.path().filename().string();
    treeEntry.hash = hash;
    treeEntry.type = ObjectType::Tree;

    tree.addEntry(treeEntry);
}
}

    ObjectDatabase db;

    return db.store(tree);
}


std::string Repository::commitTree(const std::string& treeHash,
                                   const std::string& message)
{
	std::string parent = getHeadCommit();

Commit commit(treeHash, parent, message);

    ObjectDatabase db;

	std::string hash = db.store(commit) ;
	updateHead(hash);
return hash ; 
}

std::string Repository::getHeadCommit()
{
    std::string head;

    if (!storage.readFile(".mygit/refs/heads/main", head))
        return "";

    return head;
}

bool Repository::updateHead(const std::string& commitHash)
{
    return storage.writeFile(
        ".mygit/refs/heads/main",
        commitHash
    );
}

std::string Repository::getParentCommit(const std::string& commitHash)
{
    ObjectDatabase db;

    std::string data = db.load(commitHash);

    size_t pos = data.find('\0');

    if (pos == std::string::npos)
        return "";

    data = data.substr(pos + 1);

    std::istringstream iss(data);

    std::string line;

    while (std::getline(iss, line))
    {
        if (line.rfind("parent ", 0) == 0)
            return line.substr(7);
    }

    return "";
}

std::string Repository::getCommitMessage(const std::string& commitHash)
{
    ObjectDatabase db;

    std::string data = db.load(commitHash);

    size_t pos = data.find('\0');

    if (pos == std::string::npos)
        return "";

    data = data.substr(pos + 1);

    std::istringstream iss(data);

    std::string line;

    while (std::getline(iss, line))
    {
        if (line.rfind("message ", 0) == 0)
            return line.substr(8);
    }

    return "";
}
	void Repository::log()
		{

	std::string current = getHeadCommit() ; 
		while(!current.empty())
	{
		std::cout << "commit :" << current << '\n' ;
		std::cout << "Message :" << getCommitMessage(current) << "\n\n" ;
			current = getParentCommit(current);
	}

		}
//Here as the user donnot know the hash ids , it does commit directly
std::string Repository::commit(const std::string& message)
{
    std::string treeHash = writeTree();

    if (treeHash.empty())
        return "";

    return commitTree(treeHash, message);
}

//To create new branch
bool Repository::createBranch(const std::string& branchName)
{
    std::string currentCommit = getHeadCommit();

    std::string path = ".mygit/refs/heads/" + branchName;

    if (storage.exists(path))
    {
        std::cout << "Branch already exists.\n";
        return false;
    }

    return storage.writeFile(path, currentCommit);
}

//checkout the branch
bool Repository::checkout(const std::string& branchName)
{
	std::string path = ".mygit/refs/heads/" + branchName;

    if (!storage.exists(path))
    {
        std::cout << "Branch does not exist.\n";
        return false;
    }

    return storage.writeFile(
        ".mygit/HEAD",
        "ref: refs/heads/" + branchName + "\n"
    );



}


}
