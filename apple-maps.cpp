#include <iostream>
#include <fstream>
#include <string>

#include <unordered_map>
#include <variant>

#include <glm/vec2.hpp>

using vec2 = glm::vec<2, int>;


struct NodeData{
    // A node either holds a coordinate point, an offset to another coordinate point (node)
    // or is situated at the midpoint beetween two other specified nodes
    std::variant<vec2, std::pair<std::string, vec2>, std::pair<std::string, std::string>> data;

    // Since the names are unique in this example they can be used as ids
    std::string name;

    void print(){
        std::cout << "Node: '" << this->name << '\'';

        if( std::holds_alternative< vec2 >(this->data) ){
            auto buffer = std::get< vec2 >(this->data);
            std::cout << " is at position " << buffer.x << '|' << buffer.y << std::endl;
        } else if ( std::holds_alternative< std::pair<std::string, vec2> >(this->data) ){
            auto buffer = std::get< std::pair<std::string, vec2> >(this->data);
            std::cout << " Offset of " << buffer.second.x << '|' << buffer.second.y << " to node " << buffer.first << std::endl;
        } else if ( std::holds_alternative< std::pair<std::string, std::string> >(this->data)  ){
            auto buffer = std::get< std::pair<std::string, std::string> >(this->data);
            std::cout << " is halfway between " << buffer.first << " and " << buffer.second << std::endl;
        } else {
            throw std::runtime_error("this should not happen");
        }

    }
};


std::unordered_map<std::string, NodeData> parse_file(std::string_view filename){
    auto parse_line = [](std::string_view line) -> std::pair<std::string, NodeData> {
        auto catch_not_found = [](std::size_t input) -> std::size_t {
            if( input == std::string::npos )
                throw std::runtime_error("Malformed line; no name detected");
            else
                return input;
        };

        std::pair<std::string, NodeData> result{};

        std::size_t index = catch_not_found( line.find(' ') );

        result.first = line.substr(0, index);
        result.second.name = result.first;

        // Magic number to go from "<node-id> is <'actually important character'>"
        //                                   |   |
        //         First index of whitespace       begin of position representation
        index += 4;

        // direct position specifier: "ABCDE is at -123,+456"
        if( line.at(index) == 'a' ){
            index += 3;

            std::size_t index_buffer = catch_not_found( line.find(',', index) );

            vec2 v;
            v.x = std::stoi( std::string{line.substr(index, index_buffer-index)} );

            index = index_buffer + 1;
            v.y = std::stoi( std::string{ line.substr(index) } );

            result.second.data = v;
        }

        // reference to two other points: "ABCDE is between FGHIJ and KLMNO"
        else if( line.at(index) == 'b' ){
            index += 8;

            std::size_t index_buffer = catch_not_found( line.find(' ', index) );

            std::pair<std::string, std::string> p;
            p.first = line.substr( index, index_buffer-index );

            p.second = line.substr( catch_not_found(line.find_last_of(' '))+1 );

            result.second.data = p;
        }

        // offset: "ABCDE is -45,-567 from FGHIJ"
        else {
            std::size_t index_buffer = catch_not_found( line.find(',', index) );

            std::pair<std::string, vec2> p;

            p.second.x = std::stoi( std::string{ line.substr(index, index_buffer-index) } );

            index_buffer += 1;

            p.second.y = std::stoi( std::string{ line.substr(index_buffer, catch_not_found(line.find(' ', index_buffer))) } );

            p.first = line.substr( catch_not_found(line.find_last_of(' ')+1) );

            result.second.data = p;
        }

        result.second.print();

        return result;
    };


    std::ifstream file{filename.data()};

    if( !file )
        throw std::runtime_error("Failed to open specified file");

    std::unordered_map<std::string, NodeData> result;
    
    std::string line;
    while( std::getline(file, line) ){
        result.insert( std::move(parse_line(line)) );
    }

    return result;
}


vec2 get_node_position(std::unordered_map<std::string, NodeData>& data, std::string id){
    auto it = data.find(id);

    if( it == data.end() )
        throw std::runtime_error("does not exist");

    if( std::holds_alternative< vec2 >(it->second.data) )
        return std::get<vec2>( it->second.data );
    
    else if ( std::holds_alternative< std::pair<std::string, vec2> >(it->second.data) ){
        const auto& buffer = std::get<std::pair<std::string, vec2>>(it->second.data);
        return get_node_position(data, buffer.first) + buffer.second;
    }

    else if ( std::holds_alternative< std::pair<std::string, std::string> >(it->second.data)  ){
        const auto& buffer = std::get<std::pair<std::string, std::string>>(it->second.data);
        return (get_node_position(data, buffer.first) + get_node_position(data, buffer.second)) / 2;
    }

    else {
        throw std::runtime_error("FUCK YOU");
    }
}


int main(int argc, char ** argv){
    std::unordered_map<std::string, NodeData> data;

    argc == 2 ? data = std::move(parse_file(argv[1]))
              : data = std::move(parse_file("apple-maps-instructions.txt"));

    vec2 pos = get_node_position(data, "SHOVEL");

    std::cout << "The shovel is at " << pos.x << '|' << pos.y << " :-)" << std::endl;

    return 0;
}