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

class Movie {
private:
	std::string name;
	std::string director;
	std::string releaseDate;
public:
	Movie(const std::string& name, const std::string& director, const std::string& releaseDate) {
		this->name = name;
		this->director = director;
		this->releaseDate = releaseDate;
	}
	std::string getName() const { return name; }
	std::string getDirector() const { return director; }
	std::string getReleaseDate() const { return releaseDate; }
};

struct NameComparator {
	bool operator()(const Movie& a, const Movie& b) const {
		return a.getName() < b.getName();
	}
};
struct releaseDateComparator {
	bool operator()(const Movie& a, const Movie& b) const {
		return a.getReleaseDate() < b.getReleaseDate();
	}
};

void printSet_funktor(const std::set<Movie, NameComparator>& s) {
	for (const Movie& item : s) {
		std::cout << item.getName() << std::endl;
	}
	 std::cout << std::endl;
}

bool sortName(const Movie& a, const Movie& b) {
	return a.getName() < b.getName() ? true :
		(a.getName() > b.getName() ? false : a.getReleaseDate() < b.getReleaseDate());
}

void printSet_function_comparator(const std::vector<Movie>& s) {
	for (const Movie& item : s) {
		std::cout << item.getName() << std::endl;
	}
	std::cout << std::endl;
}
void externalComparator_function()
{
	std::vector<Movie> movies;
	movies.push_back(Movie("Limonadovy Joe", "Oldrich Lipsky", "1964"));
	movies.push_back(Movie("Ostre sledovane vlaky", "Jiri Menzel", "1966"));
	movies.push_back(Movie("Kolya", "Jan Sverak", "1996"));
	movies.push_back(Movie("Hori, ma panenko", "Milos Forman", "1967"));
	movies.push_back(Movie("Cesta do praveku", "Karel Zeman", "1955"));
	movies.push_back(Movie("Vesnicko ma strediskova", "Zdenek Troska", "1985"));
	movies.push_back(Movie("Amadeus", "Milos Forman", "1984"));
	movies.push_back(Movie("Kolja", "Jan Sverak", "1996"));
	movies.push_back(Movie("Pelisky", "Jan Hrebejk", "1999"));
	movies.push_back(Movie("Spalovac mrtvol", "Juraj Herz", "1968"));
	movies.push_back(Movie("Vsichni dobri rodaci", "Vojtech Jasny", "1969"));
	std::sort(movies.begin(), movies.end(), sortName);
	printSet_function_comparator(movies);
}

void externalComparator_funktor()
{
	std::set<Movie, NameComparator> movies;
	movies.insert(Movie("Limonadovy Joe", "Oldrich Lipsky", "1964"));
	movies.insert(Movie("Ostre sledovane vlaky", "Jiri Menzel", "1966"));
	movies.insert(Movie("Kolya", "Jan Sverak", "1996"));
	movies.insert(Movie("Hori, ma panenko", "Milos Forman", "1967"));
	movies.insert(Movie("Cesta do praveku", "Karel Zeman", "1955"));
	movies.insert(Movie("Vesnicko ma strediskova", "Zdenek Troska", "1985"));
	movies.insert(Movie("Amadeus", "Milos Forman", "1984"));
	movies.insert(Movie("Kolja", "Jan Sverak", "1996"));
	movies.insert(Movie("Pelisky", "Jan Hrebejk", "1999"));
	movies.insert(Movie("Spalovac mrtvol", "Juraj Herz", "1968"));
	movies.insert(Movie("Vsichni dobri rodaci", "Vojtech Jasny", "1969"));
	printSet_funktor(movies);
}


class Movie_internal_comparator {
private:
	std::string name;
	std::string director;
	std::string releaseDate;
public:
	Movie_internal_comparator(const std::string& name, const std::string& director, const std::string& releaseDate) {
		this->name = name;
		this->director = director;
		this->releaseDate = releaseDate;
	}
	bool operator<(const Movie_internal_comparator& y) const
	{
		return name < y.name || (name == y.name && releaseDate < y.releaseDate);
	}

	std::string getName() const { return name; }
	std::string getDirector() const { return director; }
	std::string getReleaseDate() const { return releaseDate; }
};

void printSet_internal(const std::set<Movie_internal_comparator>& s) {
	for (const Movie_internal_comparator& item : s) {
		std::cout << item.getName() << std::endl;
	}
	std::cout << std::endl;
}




void Internal_Comparator()
{
	std::set<Movie_internal_comparator> movies;
	movies.insert(Movie_internal_comparator("Limonadovy Joe", "Oldrich Lipsky", "1964"));
	movies.insert(Movie_internal_comparator("Ostre sledovane vlaky", "Jiri Menzel", "1966"));
	movies.insert(Movie_internal_comparator("Kolya", "Jan Sverak", "1996"));
	movies.insert(Movie_internal_comparator("Hori, ma panenko", "Milos Forman", "1967"));
	movies.insert(Movie_internal_comparator("Cesta do praveku", "Karel Zeman", "1955"));
	movies.insert(Movie_internal_comparator("Vesnicko ma strediskova", "Zdenek Troska", "1985"));
	movies.insert(Movie_internal_comparator("Amadeus", "Milos Forman", "1984"));
	movies.insert(Movie_internal_comparator("Kolja", "Jan Sverak", "1996"));
	movies.insert(Movie_internal_comparator("Pelisky", "Jan Hrebejk", "1999"));
	movies.insert(Movie_internal_comparator("Spalovac mrtvol", "Juraj Herz", "1968"));
	movies.insert(Movie_internal_comparator("Vsichni dobri rodaci", "Vojtech Jasny", "1969"));
	printSet_internal(movies);
}


void Comparator_lambd2()
{
	auto cmp = [](const Movie& s1, const Movie& s2) {return s1.getName() < s2.getName() || (s1.getName() == s2.getName() && s1.getReleaseDate() < s2.getReleaseDate());};

	std::set<Movie, decltype(cmp)> movies(cmp);
	movies.insert(Movie("Limonadovy Joe", "Oldrich Lipsky", "1964"));
	movies.insert(Movie("Ostre sledovane vlaky", "Jiri Menzel", "1966"));
	movies.insert(Movie("Kolya", "Jan Sverak", "1996"));
	movies.insert(Movie("Hori, ma panenko", "Milos Forman", "1967"));
	movies.insert(Movie("Cesta do praveku", "Karel Zeman", "1955"));
	movies.insert(Movie("Vesnicko ma strediskova", "Zdenek Troska", "1985"));
	movies.insert(Movie("Amadeus", "Milos Forman", "1984"));
	movies.insert(Movie("Kolja", "Jan Sverak", "1996"));
	movies.insert(Movie("Pelisky", "Jan Hrebejk", "1999"));
	movies.insert(Movie("Spalovac mrtvol", "Juraj Herz", "1968"));
	movies.insert(Movie("Vsichni dobri rodaci", "Vojtech Jasny", "1969"));
	std::vector<Movie> movieVector(movies.begin(), movies.end());

	printSet_function_comparator(movieVector);
}


int main()
{
	externalComparator_funktor();
	Internal_Comparator();
	externalComparator_function();
	Comparator_lambd2();
}
