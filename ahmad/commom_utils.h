#pragma once
#include <string>
#include <fstream>
#include <sstream>



 //   موقع هذا الكود مأخوذ من       
 //https://www.sfml-dev.org/tutorials/3.0/window/inputs/

static std::string ReadFileToString(const std::string& path) {
   
    std::ifstream in(path, std::ios::in | std::ios::binary);
    if (!in) 
        
        return std::string();
 
    
    std::ostringstream ss;
    ss << in.rdbuf();

    return ss.str();
}
