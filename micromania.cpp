// This is the solution to the mircowave mania on day 5

#include <iostream>
#include <string>
#include <fstream>
#include <queue>
#include <cstdint>
#include <unordered_set>
#include <vector>

// to be used to represent numbers
using i64 = std::int64_t;

// to be used to represents digits
using i8 = std::int8_t;


[[nodiscard]] constexpr i64 ctoi(const char c) noexcept {
    return static_cast<i64>(c) - '0';
}

struct my_simple_hash_t{
    my_simple_hash_t(){}

    [[nodiscard]] constexpr std::size_t operator()(const i64& v) const noexcept {
        return static_cast<std::size_t>(v);
    }
};


class Buttons{
    public:
    Buttons(std::string_view instruction_line){

        // Marks the index where the next instruction segment will start
        std::size_t next_start = 0;

        // This is based on the premise that std::string::npos, which is greater than the length of any instruction line
        // is returned should no more seperating empty spaces ' ' be found
        while( next_start < instruction_line.size() ){
            std::size_t next_start_buffer = instruction_line.find(' ', next_start);

            if( next_start_buffer == std::string::npos )
                next_start_buffer = instruction_line.size();

            std::string_view segement = instruction_line.substr(next_start+1, next_start_buffer-next_start-2);
            
            if( segement == "bksp" )
                this->bksp_enabled = true;

            else if( segement == "oct" )
                this->oct_enabled = true;

            // replacement
            else if( segement.size() == 4 ){
                this->replacements.emplace_back(
                    ctoi(segement[0]),
                    ctoi(segement[3])
                );
            }

            // multiplying & dividing
            else if( segement.size() == 2 ){
                const auto v = ctoi(segement[1]);

                if( segement[0] == '*' )
                    this->multipliers.emplace_back(v);
                else if( segement[0] == '/' )
                    this->divisors.emplace_back(v);
                else
                    throw std::runtime_error("MALFOrmED INPUT In Buttons contructor");
            }

            // append
            else if( segement.size() == 1 )
                this->append_values.emplace_back(ctoi(segement[0]));
            else    
                throw std::runtime_error("malformed button instruction");
            

            next_start = next_start_buffer + 1;
        }

        constexpr const char * output[2] = {"false","true"};

        std::cout << instruction_line << std::endl;

        std::cout << "octal conversion enabled: " << output[this->oct_enabled] << '\n';
        std::cout << "backspace enabled: " << output[this->bksp_enabled] << '\n';

        std::cout << "Appends: ";
        for(const auto& it : this->append_values)
            std::cout << it << ',';
        
        std::cout << "\b \n";

        std::cout << "Multipliers: ";
        for(const auto& it : this->multipliers)
            std::cout << it << ',';
        
        std::cout << "\b \n";

        std::cout << "Divisors: ";
        for(const auto& it : this->divisors)
            std::cout << it << ',';
        
        std::cout << "\b \n";

        std::cout << "Replacements: ";
        for(const auto& it : this->replacements)
            std::cout << static_cast<int>(it.first) << "->" << static_cast<int>(it.second) << ',';
        
        std::cout << "\b " << std::endl;

        
    }


    [[nodiscard]] std::vector<i64> apply_all_to_queue(const i64 value) const {
        std::vector<i64> result;
        result.reserve(this->get_operation_count());

        if( value != 0 ){
            if( this->oct_enabled )
                result.push_back( this->oct(value) );
        
            if( this->bksp_enabled )
                result.push_back( this->bksp(value) );
        
            for(int i = 0; i < this->multipliers.size(); ++i)
                result.push_back( this->multiply(value, i) );
        
            for(int i = 0; i < this->divisors.size(); ++i)
                result.push_back( this->divide(value, i) );
        }

        for(int i = 0; i < this->append_values.size(); ++i)
            result.push_back( this->append(value, i) );

        for(int i = 0; i < this->replacements.size(); ++i){
            i64 buffer = this->replace(value, i);
            if( buffer != value ){
                result.push_back(buffer);
            }
        }

        return result;
    }


    [[nodiscard]] i64 get_operation_count() const noexcept {
        return this->append_values.size() + this->multipliers.size() + this->replacements.size() + 
                this->divisors.size() + static_cast<i64>(this->oct_enabled) + static_cast<i64>(this->bksp_enabled);
    }


    // Appends the number appended_value in string representation
    [[nodiscard]] inline i64 append(const i64 input, const std::size_t mode) const noexcept {
        return (input * 10) + this->append_values.at(mode);
    }


    [[nodiscard]] inline i64 multiply(const i64 input, const std::size_t mode) const noexcept {
        return input * this->multipliers.at(mode);
    }

    [[nodiscard]] inline i64 divide(const i64 input, const std::size_t mode) const noexcept {
        return input / this->divisors.at(mode);
    }

    [[nodiscard]] inline i64 replace(i64 input, const std::size_t mode) const noexcept {
        const auto pair = this->replacements[mode];

        if( input == pair.first )
            return pair.second;

        i64 result = 0;

        i64 factor = 1;

        while( input > 0 ){
            result += ((input % 10 == pair.first) ? pair.second : input % 10) * factor;

            input /= 10;

            factor *= 10;
        }

        return result;
    }

    // Backspace function, removes the last digit in string representation, if the value only has one digit 0 will be returned
    [[nodiscard]] constexpr i64 bksp(const i64 input) const noexcept {
        // Because integer division ignores results after the comma, as the comma is shifted by one digit to the left,
        // the last digit will be a decimal value and therefore ignored
        return input / 10;
    }

    // Returns the octal representation of 'input' in the format of a decimal number
    [[nodiscard]] constexpr i64 oct(i64 input) const noexcept {
        constexpr int new_base = 8;

        i64 result = 0;

        i64 factor = 1;

        while(input > 0){
            result += (input % new_base) * factor;

            input /= new_base;

            factor *= 10;
        }

        return result;
    }


    // These variables hold the values for the different operations
    std::vector<i64> append_values;
    std::vector<std::pair<i8, i8>> replacements;
    std::vector<i64> multipliers;
    std::vector<i64> divisors;

    bool bksp_enabled = false;
    bool oct_enabled = false;
};

int main(){
    std::ifstream file{"input-micromania.txt"};

    std::string line;
    std::getline(file, line);

    Buttons buttons{line};

    std::queue<i64> queue{};
    std::unordered_set<i64, my_simple_hash_t> results;
    results.insert(0);
    queue.push(0);

    std::cout << '\n';
    constexpr int pass_count = 3, value_limit = 10000;

    results.reserve(value_limit);

    i64 sum = 0;

    std::size_t previous_size = 0, i = 0;

    while( previous_size < results.size() ) {
        previous_size = results.size();

        std::size_t count = queue.size();

        std::cout << "Pass " << i << std::endl;

        for( int j = 0; j < count; ++j ){

            const auto buffer = buttons.apply_all_to_queue(queue.front());

            std::cout << queue.front() << ": {";
            for(const auto& it : buffer){
                if( it < value_limit )
                    if( results.insert(it).second == true){
                        queue.push(it);
                        std::cout << it << ',';
                        sum += it;
                    }
            }
            std::cout << "\b}" << std::endl;

            queue.pop();
        }
        std::cout << "Current sum of " << sum << '\n' << std::endl;

        i++;
    }


    std::cout << "Total sum of " << sum << " reached." << std::endl;

}