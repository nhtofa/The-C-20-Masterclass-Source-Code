#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <cstring>

// Regular class template
template <typename T>
class Adder
{
public:
	Adder(){
    }
	T add(T x, T y);
	void do_something(){
		std::cout << "Doing something..." << std::endl;
	}
};

template <typename T>
T Adder<T>::add(T a, T b)
{
	return a+b;
}


// Template specialization
template <>
class Adder <char*>
{
public:
	Adder(){
    }
    template <std::size_t N>
    char* add(char (&destination)[N], std::string_view suffix)
    {
        auto end = std::find(destination, destination + N, '\0');
        auto available = static_cast<std::size_t>(destination + N - end);
        if (suffix.size() >= available) {
            throw std::length_error("Destination is too small for the concatenated string");
        }
        if (!suffix.empty()) {
            std::memmove(end, suffix.data(), suffix.size());
        }
        end[suffix.size()] = '\0';
        return destination;
    }
};
