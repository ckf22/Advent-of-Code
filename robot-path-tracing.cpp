#include <iostream>
#include <string>
#include <array>
#include <fstream>


inline constexpr int color_count = 6;
enum Color{
    red = 0,
    orange = 1,
    yellow = 2,
    green = 3,
    blue = 4,
    violet = 5
};



[[nodiscard]] constexpr Color get_color_from_char(const char v){
    switch(v){
        case 'r':
            return red;
        case 'o':
            return orange;
        case 'y':
            return yellow;
        case 'g':
            return green;
        case 'b':
            return blue;
        case 'v':
            return violet;
        default:
            std::cout << "Yuck Fou" << std::endl;
            throw std::string{"fuck you"};
    }
}

[[nodiscard]] constexpr int distance(const Color c1, const Color c2){
    return (c1 == c2) ? color_count : (color_count+static_cast<int>(c2)-static_cast<int>(c1)) % color_count;
}



int main(){
    std::ifstream file{"input-path-tracing.txt", std::ios::ate};

    std::string data;
    data.resize(std::size_t{file.tellg()}-1);
    file.seekg(0);

    file.read(data.data(), data.size());

    file.close();


    std::array<unsigned int, 6> o{};

    Color last_color = red;

    unsigned int sum = 0;

    for(int i = 0; i < data.size(); ++i){
        Color current_color = get_color_from_char(data[i]);

        o[static_cast<int>(current_color)] += 1;

        sum += distance(last_color, current_color);
        last_color = current_color;
    }

    std::cout << sum << std::endl;

    for(int i = 0; i < o.size(); ++i){
        std::cout << i << ": " << o[i] << std::endl;
    }

    return 0;

}