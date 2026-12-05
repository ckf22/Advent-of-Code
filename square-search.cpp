#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <array>

struct Pos{
    int x = 0, y = 0;

//    [[nodiscard]] constexpr bool operator==(const Pos other) const noexcept {
//        return x == other.x && y == other.y;
//    }

    friend std::ostream& operator<<(std::ostream& o, const Pos& pos){
        o << '(' << pos.x << '/' << pos.y << ')';
        return o;
    }
};


/*
struct my_hash_t{
    my_hash_t(){}

    [[nodiscard]] constexpr inline std::size_t st(const Pos p) const noexcept {
        std::size_t ret = static_cast<std::size_t>(p.x) << 32;
        ret = ret | static_cast<std::size_t>(p.y);
        return ret;
    }
    [[nodiscard]] inline std::size_t operator()(const std::array<Pos,4>& p) const noexcept {

        std::array<std::size_t, 4> b{st(p[0]), st(p[1]), st(p[2]), st(p[3])};

        std::size_t ret = b[0];
        ret = (ret * 31) + (ret >> 31);

        ret += b[1];
        ret = (ret * 31) + (ret >> 31);

        ret += b[2];
        ret = (ret * 31) + (ret >> 31);

        ret += b[3];
        ret = (ret * 31) + (ret >> 31);

        return ret;
    }
};*/


[[nodiscard]] inline constexpr std::array<Pos, 4> get_square_corners(const Pos anchor, const Pos p2) noexcept {
    const int dx = p2.x - anchor.x;
    const int dy = p2.y - anchor.y;

    return { anchor, p2, {anchor.x - dy, anchor.y + dx}, {p2.x - dy, p2.y + dx} };
}

[[nodiscard]] inline constexpr bool pos_legal(const Pos& p, const int dimension) noexcept {
    return p.x >= 0 && p.x < dimension && p.y >= 0 && p.y < dimension;
}

[[nodiscard]] inline constexpr bool all_pos_legal(const std::array<Pos, 4> p, const int dimension){
    return pos_legal(p[0], dimension) && pos_legal(p[1], dimension) && pos_legal(p[2], dimension) && pos_legal(p[3], dimension);
}


int main(){

    std::ifstream file{"input-square-search.txt"};
    //std::ifstream file{"test-data.txt"};

    if( !file ){
        std::cerr << "FUCK" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<bool>> data;

    std::vector<Pos> trees;

    std::string line;
    while( std::getline(file, line) ){
        std::vector<bool> append;
        append.resize(line.size());

        for(int i = 0; i < line.size(); ++i){
            append[i] = (line[i] == '#');
            if(line[i] == '#'){
                trees.push_back( Pos{  i, static_cast<int>(data.size()) }  );
            }
        }
        
        data.push_back(std::move(append));
    }

    for(const auto& it : data){
        if( it.size() != data.size() ){
            std::cout << "FUCK" << std::endl;
            return EXIT_FAILURE;
        }
    }

    const int dimension = data.size();

    int count = 0;

    for(int check_size = 2; check_size <= dimension; check_size++){
        for(int x = 0; x <= dimension - check_size; ++x){
            for(int y = 0; y <= dimension - check_size; ++y){
                if( data[x][y] == true && data[x+check_size-1][y] == true &&
                     data[x][y+check_size-1] == true && data[x+check_size-1][y+check_size-1] == true ){
                    count++;
                }
            }
        }
    }

    std::cout << "Number of squares: " << count << std::endl;

    //std::unordered_set<std::array<Pos,4>, my_hash_t> s{};

    int count2 = 0;

    for(int i = 0; i < trees.size(); ++i){
        for(int j = i+1; j < trees.size(); ++j){
            const Pos anchor = trees[i];
            const Pos p2 = trees[j];
            const int dx = p2.x - anchor.x;
            const int dy = p2.y - anchor.y;

            if( (dx != 0 || dy != 0) && dx > 0){
                auto buffer = get_square_corners(anchor, p2);

                if( all_pos_legal(buffer, dimension) ){
                    if( data[buffer[2].y][buffer[2].x] && data[buffer[3].y][buffer[3].x] ){
                        //std::sort(buffer.begin(), buffer.end(), [](const Pos& a, const Pos& b){
                        //    return a.x < b.x || (a.x == b.x && a.y < b.y);
                        //});
                        //s.insert(buffer);
                        count2++;
                    }
                }
            }
        }
    }

    std::cout << "Number of rotated squares: " << count2 << std::endl;

    file.close();

    return 0;

}