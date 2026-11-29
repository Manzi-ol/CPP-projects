#include "library.h"
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <conio.h>
void Book::getIsbn(std::string isbn)
{
	Book::ISBN = isbn;
}
void Book::getTitle(std::string title)
{
	Book::Title = title;
}
void Book::getAuthor(std::string author)
{
	Book::Author = author;
}
void Book::getCpRt_date(int date)
{
	Book::Copyright_date = date;
}
void Book::getGenre(Genre genre)
{
	this->Book::genre = genre;
}
Book::Book(std::string isbn, std::string title, std::string author, int date, Genre genre)
{
	Book::getIsbn(isbn);
	Book::getTitle(title);
	Book::getAuthor(author);
	Book::getCpRt_date(date);
	Book::getGenre(genre);
}
void Book::B_checkout(std::string t)
{
	if(Book::Title == t)
	{
		Book::Checked_out = true;
	}
}
void Book::B_checkin(std::string t)
{
	if(Book::Title == t)
	{
		Book::Checked_out == false;
	}
}
bool Book::operator == (Book b1)
{
	if(Book::ISBN == b1.ISBN)
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Book::operator != (Book b2)
{
	if(Book::ISBN != b2.ISBN)
	{
		return true;
	}
	else
	{
		return false;
	}
}
std::ostream& operator << (std::ostream& out, Genre& g)
{
	out<<g<<std::endl;
	return out;
}
std::ostream& operator << (std::ostream& out, Book& b3)
{
	out<<"Book ISBN: "<<b3.ISBN<<std::endl;
	out<<"Book Title: "<<b3.Title<<std::endl;
	out<<"Book Author: "<<b3.Author<<std::endl;
	out<<"Book Genre: "<<b3.genre<<std::endl;
	return out;
}
Patron::Patron(std::string un, std::string cn)
{
	Patron::User_name = un;
	Patron::Card_number = cn;
}
void Patron::P_data()
{
	std::cout<<"User Name: "<<Patron::User_name<<std::endl;
	std::cout<<"User Card Number: "<<Patron::Card_number<<std::endl;
	if(Patron::Owed_fees == 0)
	{
		std::cout<<"Fees status: no fees!"<<std::endl;
	}
	else
	{
		std::cout<<"Fees status: has fees"<<std::endl;
	}
}
bool Patron::Check_fees()
{
	if(Patron::Owed_fees == 0)
	{
		return false;
	}
	else
	{
		return true;
	}
}
void Transaction::Activity(int action,std::string title)
{
	if(action == 1)
	{
		B_checkout(title);
		time_t c_t = time(0);
		Transaction::Date = ctime(&c_t);	
	}
	else if(action == 2)
	{
		B_checkin(title);
		time_t c_t = time(0);
		Transaction::Date = ctime(&c_t);
	}
	else{	}
}

void Patron::P_f_set()
{
	if(Patron::Owed_fees == 0)
	{
		Patron::Owed_fees ++;
	}
}

void Library::add_books()
{
	Book b1("CE101","Computer Science","Arcade",2002,Genre::fiction);
	Library::books.push_back(b1);
}
void Library::add_patrons()
{
	Patron p1("Manzi Olivier","M2250");
	Library::patrons.push_back(p1);
}

void Library::start()
{
	Library::add_books();
	Library::add_patrons();
	std::string unm,cdn,tn;
	std::cout<<"Enter your names: ";
	std::getline(std::cin,unm);
	std::cout<<"Enter your card number: ";
	std::getline(std::cin,cdn);
	char act;
	std::string t;
	std::cout<<"----Activity List----"<<std::endl;
	std::cout<<"1.Check out the book"<<std::endl;
	std::cout<<"2.Check in a book"<<std::endl;
	std::cout<<"Choose option: ";
	while(true)
	{
		act = _getch();
		if(act == '1')
		{
			std::cout<<act<<std::endl;
			std::cout<<"Enter title of book to check out: ";
			std::getline(std::cin,tn);
			Library::check_out_books(unm,cdn,tn);
			break;
		}
		else if(act == '2')
		{
			std::cout<<act<<std::endl;
			std::cout<<"Enter title of book to check in: ";
			std::getline(std::cin,tn);
			Library::check_in_books(unm,cdn,tn);
			break;
		}
		else
		{
			continue;
		}
	}
}

void Library::check_out_books(std::string unm, std::string cdn, std::string tn)
{
	bool p_exist = false, b_exist = false;
	for(int i = 0; i < Library::patrons.size(); i++)
	{
		if(patrons[i].User_name == unm && patrons[i].Card_number == cdn)
		{
			p_exist = true;
			for(int j = 0; j < Library::books.size(); j++)
			{
				if(books[j].Title == tn)
				{
					if(patrons[i].Check_fees())
					{
						std::cout<<"You have fees, you are not allowed to check out a book!\n";
						break;
					}
					else
					{
						Transaction tr;
						tr.Activity(1,tn);
						transactions.push_back(tr);
						break;	
					}
				}
				else
				{
					std::cout<<"no book with such title!\n";
					break;
				}
			}
		}
	}
	if(p_exist == false)
	std::cout<<"No such user name or card number."<<std::endl;
}
void Library::check_in_books(std::string unm, std::string cdn, std::string tn)
{
	bool p_exist = false;
	for(int i = 0; i < Library::patrons.size(); i++)
	{
		if(patrons[i].User_name == unm && patrons[i].Card_number == cdn)
		{
			p_exist = true;
			for(int j = 0; j < Library::books.size(); j++)
			{
				if(books[j].Title == tn)
				{
					if(patrons[i].Check_fees())
					{
						Transaction tr;
						tr.Activity(2,tn);
						transactions.push_back(tr);
						break;
					}
					else
					{
						std::cout<<"You have no fees, you are not allowed to check in a book!\n";
						break;	
					}
				}
				else
				{
					std::cout<<"no book with such title!\n";
					break;
				}
			}
		}
	}
	if(p_exist == false)
	std::cout<<"No such user name or card number."<<std::endl;
}
void Library::display_o_patrons()
{
	
}