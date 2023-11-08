#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <sstream>
#include <set>
#include <unordered_map>
#include <format>
#include <ostream>
class Movie
{
private:
std::string name_;
std::string releaseDate_;
std::string genre_;
unsigned short rating_;
std::set<std::string> actors_;
public:
    Movie(std::string n, std::string r, std::string g, unsigned short ra, std::set<std::string> a) :name_(n), releaseDate_(r), genre_(g), rating_(ra), actors_(a){}
public:
    inline const std::string& name() { return name_; };
    inline const std::string& releaseDate() { return releaseDate_; };
    inline const std::string& genre() { return genre_; };
    inline unsigned short rating() { return rating_; };
    inline const std::set<std::string> actors() { return actors_; };
    void print_json()
    {
        std::stringstream s;
        s << "{";
        s << "\"name\": " << name_;
        s <<  ", \"year\" : ", releaseDate_;
        s << ", \"genre\" : " << genre_;
        s << ", \"rating\" : " << rating_;
        s<< ", \"actors\" : [";
        std::set<std::string>::iterator itr;
        for (itr = actors_.begin();
            itr != actors_.end(); itr++)
        {
            s << "\"" << *itr << "\",";
        }
        s << "]}";
        std::cout << s.str() << std::endl;
    };
};
int main()
{
    //std::set<std::string> actors{"Pavel","Pepa","Alfred"};
    Movie movie{ "Movie","1920","action",74,{"Pavel","Pepa","Alfred"} };
    movie.print_json();

}
