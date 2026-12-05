#include <iostream>
#include <string>
#include <fstream>
#include <vector>

constexpr int max_line_size = 8;

enum Color{
    NONE = 0,
    red = 1,
    orange = 2,
    yellow = 3,
    green = 4,
    blue = 5,
    violet = 6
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
            throw std::runtime_error("Wrong character");
    }
}


[[nodiscard]] int get_instruction_count(const std::string_view line){

    // Used to save whether a particular spot in the current try_length is occupied by a color
    // mod_occurences is short for modulo occurences, with modulo meaning the position in the line % try_length
    // The function does not use all of the vector for every runthrough
    std::vector<Color> mod_occurences{};
    mod_occurences.resize(line.size());

    bool break_flag = false;
    
    for(int try_length = 1; try_length <= line.size(); ++try_length){

        // Resetting the array
        for(auto& it : mod_occurences)
            it = NONE;

        //std::cout << "Try length " << try_length << std::endl;
        for(int i = 0; i < line.size(); ++i){
            if( line[i] != '?' ){

                const Color color = get_color_from_char(line[i]);

                // Should another value (v for v!=NONE) than (the current one saved in)<color> be saved in 'mod_occurences' the
                // printer_tokens would be impossible for the current try_length

                if( mod_occurences[i % try_length] != color && mod_occurences[i % try_length] != NONE ){
                    break_flag = true;
                    //std::cout << "BREAK_STATEMENT, on i=" << i << ", index=" << i % try_length << "; color registered: "
                    //     << static_cast<int>(mod_occurences[i % try_length]) << "; new color: " << static_cast<int>(color) << "; WTF" << std::endl;
                    break;
                } else {
                    mod_occurences[ i % try_length ] = color;
                }

            }
        }

        // If 'break_flag' was not triggered, it means that no overlaps in the printer tokens was recorded.
        // Therefore the current try_length works

        if( break_flag == false )
            return try_length;


        break_flag = false;
    }

    throw std::runtime_error("THIS STATEMENT SHOULD NOT BE REACHED");
}

int main(){

    std::ifstream file{"input-label.txt"};

    if( !file ){
        std::cout << "Yuck Fou" << std::endl;
        return EXIT_FAILURE;
    }

    
    int instruction_count = 0;

    // TEMP 
    int line_count = 0;

    std::string mega_line;

    std::string line;
    while( std::getline(file, line) ){
        //std::cout << "Line " << line_count++ << ": '" << line << "'\n";
        instruction_count += get_instruction_count(line);
        mega_line.append(std::move(line));
    }

    file.close();

    std::cout << "Required tokens: " << instruction_count << std::endl;

    std::cout << "Continous string, " << get_instruction_count(mega_line) << " instructions" << std::endl;

}