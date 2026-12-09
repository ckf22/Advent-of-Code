#include <iostream>
#include <string>
#include <fstream>

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <array>

#include <limits>
#include <cmath>

#include <glm/glm.hpp>

using u64 = std::uint64_t;
using u8 = std::uint8_t;

constexpr int max_connections = 4;

struct NodeData{
    u64 connections[max_connections]{};
    u8 used_connections = 0;
};


std::unordered_map<u64, NodeData> generate_node_map(std::string filename){

    // This lambda generates the NodeData from the line
    auto generate_node_data = [](std::string_view line) -> std::pair<u64, NodeData> {
        std::pair<u64, NodeData> result{};

        std::size_t hyphon_index = line.find('-', 0);

        result.first = std::stoul(  std::string{line.substr( 0, hyphon_index )}  );

        while( hyphon_index < line.size() ){
            hyphon_index += 1;

            std::size_t next_index = line.find(',', hyphon_index+1);

            result.second.connections[ result.second.used_connections ]
             = std::stoul(  std::string{line.substr( hyphon_index, next_index-hyphon_index )}  );
            
            result.second.used_connections += 1;

            hyphon_index = next_index;
        }

        return result;
    };


    std::ifstream file{filename};

    if(!file.is_open())
        throw std::runtime_error("Failed to open file");


    std::unordered_map<u64, NodeData> result;

    std::string line;
    while(std::getline(file, line)){
        result.insert(  generate_node_data(line)  );
    }

    return result;
}



void format_node_map(std::unordered_map<u64, NodeData>& node_map){

    auto add_node_to_connections = [&node_map](u64 target_node, u64 new_connection){
        auto it = node_map.find(target_node);

        if( it == node_map.end() )
            it = node_map.insert({target_node, NodeData{}}).first;

        u8 index = std::numeric_limits<u8>::max();
        for(u8 i = 0; i < max_connections; ++i)
            if( it->second.connections[i] == new_connection )
                index = i;


        if( index == std::numeric_limits<u8>::max() ){
            it->second.connections[ it->second.used_connections ] = new_connection;
            it->second.used_connections += 1;
        }
    };

    
    for(const auto& it : node_map){
        
        for(int i = 0; i < it.second.used_connections; ++i)
            it.second.connections[i] == 0 ? 
                 throw std::runtime_error("WRONG FOrMATIing You IDiot") : 
                  add_node_to_connections(it.second.connections[i], it.first);
    }
}



void remove_nodes(std::unordered_map<u64, NodeData>& node_map, const std::vector<u64>& to_be_deleted){

    auto remove_node = [&node_map](u64 node){
        auto it = node_map.find(node);

        if( it == node_map.end() )
            throw std::runtime_error("ERROR");
        
        // The key of the element is stored in a variable because the 
        // subsequent removal operations might invalidate the iterator
        const NodeData data = it->second;

        node_map.erase(it);

        for(int i = 0; i < data.used_connections; ++i){

            it = node_map.find( data.connections[i] );

            if( it == node_map.end() )
                throw std::runtime_error("ERROR");


            u8 index = std::numeric_limits<u8>::max();
            for( int j = 0; j < max_connections; ++j ){
                if( it->second.connections[j] == node )
                    index = j;
            }

            if( index == std::numeric_limits<u8>::max() )
                throw std::runtime_error("Node map was not formatted properly");

            // Removing element
            it->second.used_connections -= 1;

            // Moving last element into the removed slot
            if( index != it->second.used_connections )
                it->second.connections[index] = it->second.connections[ it->second.used_connections ];

            // No matter the case the last element is always emptied
            it->second.connections[ it->second.used_connections ] = 0;
        }
    };


    for(const auto& it : to_be_deleted){
        remove_node(it);
    }
}



u64 get_distance(std::unordered_map<u64, NodeData>& node_map, u64 node1, u64 node2){
    if( node1 == node2 )
        return 0;

    // key of pair represents the current node, the value current distance
    std::queue<std::pair<u64, u64>> queue;

    std::unordered_set<u64> visited;


    queue.emplace( node1, 0 );
    visited.insert( node1 );

    while(!queue.empty()){
        const std::pair<u64, u64> current = queue.front();

        queue.pop();


        auto it = node_map.find(current.first);

        if( it == node_map.end() )
            throw std::runtime_error("njet registry");


        const NodeData data = it->second;

        for( int i = 0; i < data.used_connections; ++i ){
            if( visited.find(data.connections[i]) == visited.end() ){
                if(data.connections[i] == node2)
                    return current.second+1;

                visited.insert(data.connections[i]);
                queue.emplace(data.connections[i], current.second+1);
            }
        }
    }

    throw std::runtime_error("This part should not be reached");
}



void print(std::unordered_map<u64, NodeData>& node_map){
    for(const auto& it : node_map){
        std::cout << it.first << '-';
        for(int i = 0; i < it.second.used_connections; ++i)
            std::cout << it.second.connections[i] << ',';
        std::cout << '\n';
    }
    std::cout.flush();
}


int main(int argc, char ** argv){
    std::unordered_map<u64, NodeData> node_map;

    if( argc == 2 )
        node_map = std::move(generate_node_map(argv[1]));
    else
        node_map = std::move(generate_node_map("input-day6-grid-search.txt"));


    format_node_map(node_map);

    std::unordered_map<u64, NodeData> task1 = node_map;


    std::vector<u64> to_be_deleted;
    
    to_be_deleted.reserve( sqrt(task1.size()) );

    while( task1.size() > 1 ){

        to_be_deleted.resize(0);

        for(const auto& it : task1){
            if(it.second.used_connections < 4)  
                to_be_deleted.emplace_back(it.first);
        }

        remove_nodes(task1, to_be_deleted);
    }

    for(const auto& it : task1){
        std::cout << "The light at the center has the id " << it.first << std::endl;
    }



    std::vector<std::vector<u64>> grid;

    


    return 0;
}