#ifndef LIBRARY_H
#define LIBRARY_H
#include <iostream>
#include <vector>
#include <string>
enum class Genre
{
	fiction,
	nonfiction,
	periodical,
	biography,
	children
};
class Book
{
	public:
		std::string ISBN, Title, Author;
		int Copyright_date;
		bool Checked_out;
		Genre genre;
		Book(){};
		Book(std::string isbn, std::string title, std::string author, int date, Genre genre);
		void getIsbn(std::string isbn);
		void getTitle(std::string title);
		void getAuthor(std::string author);
		void getCpRt_date(int date);
		void getGenre(Genre genre);
		void B_checkout(std::string t);
		void B_checkin(std:: string t);
		bool operator == (Book b1);
		bool operator != (Book b2);
		friend std::ostream& operator << (std::ostream& out, Book& b3);
};

std::ostream& operator << (std::ostream& out, Book& b3);
std::ostream& operator << (std::ostream& out, Genre& g);

class Patron
{
	public:
		std::string User_name, Card_number;
		int Owed_fees = 0;
		Patron(){};
		Patron(std::string un, std::string cn);
		void P_data();
		bool Check_fees();	
		void P_f_set();
};

class Transaction: public Book, Patron
{
	public:
		std::string Date;
		void Activity(int action, std::string title);
};

class Library
{
	std::vector<Book> books;
	std::vector<Patron> patrons;
	std::vector<Transaction> transactions;
	public:
		void add_books();
		void add_patrons();
		void add_Transactions();
		void check_out_books(std::string unm, std::string cdn, std::string tn);
		void check_in_books(std::string unm, std::string cdn, std::string tn);
		void display_o_patrons();
		void start();
};

#endif