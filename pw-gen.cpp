#include <iostream>
#include <string>
#include <fstream>

#include <algorithm>

struct Info{
    std::string seed;
    std::size_t length;
    std::size_t start;
};

Info read_file(std::string_view filename){
    std::ifstream file{ filename.data() };

    if( !file )
        throw std::runtime_error("Failed to open file");
    
    // Not catching the exceptions is intentional as catching errors
    // as early as possible prevents further complications

    Info result;

    std::string line;

    // First line contains the seed
    std::getline(file, line);

    // Magic number, the content of the seed starts there
    result.seed = line.substr(6);


    // Second line contains the Password start in the sequence
    std::getline(file, line);

    // Magic number
    result.start = std::stoul( std::string{line.substr(16)} );


    // Second line contains the Password start in the sequence
    std::getline(file, line);

    // Magic number
    result.length = std::stoul( std::string{line.substr(17)} );


    return result;

}


std::string hash_password(const Info info){
    auto passthrough = [](std::string& pw, std::size_t iteration){
        std::string buffer = pw.substr(iteration-1, iteration);

        std::reverse(buffer.begin(), buffer.end());

        pw += buffer;
    };

    std::string pw = info.seed;

    for(std::size_t i = 1; pw.size() < info.start + info.length; ++i){
        std::cout << pw << std::endl;
        passthrough(pw, i);
    }

    return pw;
}


int main(int argc, char ** argv){
    Info data{};

    argc == 2 ? data = std::move(read_file(argv[1]))
              : data = std::move(read_file("input-day7.txt"));

    std::string pw = hash_password(data);

    std::cout << pw.substr(data.start-1, data.length) << std::endl;


    return 0;
}