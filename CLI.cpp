#include "CLI.hpp"
#include "Repository.hpp"

#include <iostream>
#include <string>

namespace minigit
{

int CLI::run(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: minigit <command>\n";
        return 1;
    }

    Repository repo;

    std::string command = argv[1];

    if (command == "init")
    {
        return repo.init() ? 0 : 1;
    }

    if (command == "hash-object")
    {
        if (argc < 3)
        {
            std::cout << "Usage: minigit hash-object <file>\n";
            return 1;
        }

        std::string hash = repo.hashObject(argv[2]);

        if (hash.empty())
        {
            std::cout << "Failed to hash file.\n";
            return 1;
        }

        std::cout << hash << '\n';
        return 0;
    }

if (command == "cat-file")
{
    if (argc < 3)
    {
        std::cout << "Usage: minigit cat-file <hash>\n";
        return 1;
    }

    std::string content = repo.catFile(argv[2]);

    if (content.empty())
    {
        std::cout << "Object not found.\n";
        return 1;
    }

    std::cout << content << '\n';

    return 0;
}

if(command == "write-tree")
{
    std::string hash = repo.writeTree();

    if(hash.empty())
    {
        std::cout << "Failed to create tree\n";
        return 1;
    }

    std::cout << hash << '\n';

    return 0;
}

if (command == "commit-tree")
{
    if (argc < 4)
    {
        std::cout << "Usage: minigit commit-tree <tree_hash> <message>\n";
        return 1;
    }

    std::string hash = repo.commitTree(argv[2], argv[3]);

    if (hash.empty())
    {
        std::cout << "Commit failed\n";
        return 1;
    }

    std::cout << hash << '\n';
    return 0;
}

if (command == "test")
{
    if (argc < 3)
    {
        std::cout << "Usage: minigit test <commit_hash>\n";
        return 1;
    }

    std::cout << "Parent : "
              << repo.getParentCommit(argv[2]) << '\n';

    std::cout << "Message: "
              << repo.getCommitMessage(argv[2]) << '\n';

    return 0;
}

	if(command == "log")
{
repo.log() ;
return 0;
}

if(command == "commit")
{
if (argc < 3)
    {
        std::cout << "Usage: minigit commit <message>\n";
        return 1;
    }

    std::string hash = repo.commit(argv[2]);

    if (hash.empty())
    {
        std::cout << "Commit failed\n";
        return 1;
    }

    std::cout << "Commit: " << hash << '\n';

    return 0;



}

if (command == "branch")
{
    if (argc < 3)
    {
        std::cout << "Usage: minigit branch <branch_name>\n";
        return 1;
    }

    if (!repo.createBranch(argv[2]))
        return 1;

    std::cout << "Branch created successfully.\n";

    return 0;
}

if (command == "checkout")
{
    if (argc < 3)
    {
        std::cout << "Usage: minigit checkout <branch>\n";
        return 1;
    }

    if (!repo.checkout(argv[2]))
        return 1;

    std::cout << "Switched to branch '"
              << argv[2]
              << "'\n";

    return 0;
}


    std::cout << "Unknown command: " << command << '\n';
    return 1;

} // namespace minigit

}
