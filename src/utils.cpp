#include "utils.h"
#include <cstdlib>
#include <iostream>
#include <vector>

#ifdef _WIN32
    const char filePathDelimeter = ';';
#else
    const char filePathDelimeter = ':';
#endif

namespace utils{
    std::vector<std::string> parsePathVariable(){
        std::string pathVar = getenv("PATH");
    
        //standard delimeter here
        // then substring to find 

        std::vector<std::string> filePaths;
        int filePathLowerBound = 0;
        for(int i = 0; i <= pathVar.size();++i){
            if(pathVar[i] == filePathDelimeter || i == pathVar.size()){
                //i - filepathlowerbound as the n argument is the length e.g n steps from the lower bound to the end
                std::string path = pathVar.substr(filePathLowerBound,i - filePathLowerBound);
                filePaths.push_back(path);
                filePathLowerBound = i + 1;
            }
        }
        return filePaths;
    }
}