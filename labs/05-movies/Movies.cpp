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
	Movie(std::string&& n, std::string&& r, std::string&& g, unsigned short&& ra, std::set<std::string>&& a) :name_(n), releaseDate_(r), genre_(g), rating_(ra), actors_(a) {}
	Movie(const std::string& n, const std::string& r, const std::string& g, const unsigned short ra, const std::set<std::string>& a)
		: name_(n), releaseDate_(r), genre_(g), rating_(ra), actors_(a) {}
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
		s << ", \"year\" : "<< releaseDate_;
		s << ", \"genre\" : " << genre_;
		s << ", \"rating\" : " << rating_;
		s << ", \"actors\" : [";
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


class Database
{
public:
	static void import_csv(const std::string& filename, std::vector<Movie>& movies)
	{
		std::ifstream file(filename);
		import_csv(file, movies);
	}

	static void import_csv(std::istream& stream, std::vector<Movie>& movies)
	{
		movies.clear(); // Vyprázdníme existující data

		std::string line;
		std::getline(stream, line); // Přeskočíme hlavičku

		while (std::getline(stream, line))
		{
			std::stringstream streamLine(line);
			std::string name;
			std::string releaseDate;
			std::string genre;
			std::string actors;
			std::string temprating;
			unsigned short rating;

			std::getline(streamLine, name, ';');
			std::getline(streamLine, releaseDate, ';');
			std::getline(streamLine, genre, ';');
			std::getline(streamLine, actors, ';');
			std::getline(streamLine, temprating, ';');
			rating = std::stoi(temprating);
			//streamLine >> rating;
			std::set<std::string> actorSet;
			std::istringstream actorStream(actors);
			std::string actor;
			while (std::getline(actorStream, actor, ','))
			{
				actorSet.insert(actor);
			}
			movies.emplace_back(name, releaseDate, genre, rating, actorSet);

		}

	}
	static void query_and_print_all(std::vector<Movie>& movies)
	{
		for (Movie& movie : movies) {
			movie.print_json();
		}
	}
	static void query_older_with_actor_print_all( std::vector<Movie>& movies, unsigned short year, const std::string& actor)
	{
		short releasedate;
		for (Movie& movie : movies) 
		{
			releasedate= std::stoi(movie.releaseDate());
			auto actorsSet = movie.actors();
			auto it = actorsSet.find(actor);
			if (releasedate <= year  && it != actorsSet.end())
			{
				movie.print_json();
			}
			
		}
	}
};


int main(int argc, char* argv[])
{
	std::vector<Movie> movies;
	const std::vector<std::string> arg(argv, argv + argc);
	Database::import_csv(arg[1], movies);


	Database::query_and_print_all(movies);
	Database::query_older_with_actor_print_all(movies, 1930, "Pepa");
	return 0;
}

