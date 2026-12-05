#include <iostream>
#include <array>
#include <vector>
#include <fstream>
#include <cstdint>
#include <chrono>
#include <unordered_map>

[[nodiscard]] inline constexpr int get_three_digit_number(const char* s){
    int res = static_cast<int>(s[0])-'0';
    res *= 10;
    res += static_cast<int>(s[1])-'0';
    res *= 10;
    res += static_cast<int>(s[2])-'0';   
    return res;
}

int main(){

    std::chrono::high_resolution_clock::time_point t0 = std::chrono::high_resolution_clock::now();

    std::ifstream file{"input-three-most-common-ids.txt", std::ios::binary | std::ios::ate };

    if( !file ){
        std::cout << "fuck" << std::endl;
        return 1;
    }

    std::vector<char> file_data;
    file_data.resize(file.tellg());

    file.seekg(0);

    file.read(file_data.data(), file_data.size());

    file.close();
    

    std::array<short, 1001> occurences{0};
    occurences[1000] = 0;


    short i1 = 1000, i2 = 1000, i3 = 1000;

    constexpr int it_step = 4;

    int i = 0;

    for(char * it = file_data.data(); it < file_data.end().base(); it += 4 ){
        short id = get_three_digit_number(it);

        occurences[id] += 1;

        short new_count = occurences[id];

        
        if( new_count > occurences[i1] ){
            i3 = i2;
            i2 = i1;
            i1 = id;
        } else if ( new_count > occurences[i2] ){
            i3 = i2;
            i2 = id;
        } else if ( new_count > occurences[i3] ){
            i3 = id;
        }
    }

    for(int i = 0; i < occurences.size(); ++i){
        if(occurences[i] != 0 && occurences[i] < 3)
            std::cout << i << ':' << occurences[i] << '\n';
    }

    std::cout << "i1: " << i1 << '{' << static_cast<int>(occurences[i1]) << "}, i2: " << i2
             << '{' << static_cast<int>(occurences[i2]) << "}, i3: " << i3 << '{' << static_cast<int>(occurences[i3]) << "}\n";

    std::cout << "Result: " << static_cast<int>(i1) * static_cast<int>(i2) * static_cast<int>(i3) << '\n';

    std::cout << "Time: " << static_cast<float>((std::chrono::high_resolution_clock::now()-t0).count())/1000000 << "ms\n";
}