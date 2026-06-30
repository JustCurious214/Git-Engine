#include <iostream>
#include "CLI.hpp"
#include "Commit.hpp"

using namespace minigit;

int main(int argv , char* argc[])
{
    	CLI cli ; 
	cli.run(argv , argc);
 	return 1 ; 
}
