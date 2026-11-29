#include "hangman.h"
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <fstream>
#include <random>
#include <cctype>

hangman_game::hangman_game(int sX, int sY)
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	if(GetConsoleScreenBufferInfo(h,&info))
	{
		hangman_game::posX = info.dwCursorPosition.X + sX;
		hangman_game::posY = info.dwCursorPosition.Y + sY;	
	}	
}


void hangman_game::cordinate(int x , int y)
{
	COORD c = {short(x + hangman_game::posX),short(y + hangman_game::posY)};
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),c);
}

void hangman_game::screen_clear(int cx, int cy)
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD c = {short(cx + hangman_game::posX),short(cy + hangman_game::posY)};
	DWORD written;
	FillConsoleOutputCharacter(h, ' ', 1000000, c, &written);
}


void hangman_game::hangman_place(int x, int y)
{
	hangman_game::cordinate(0,0);
	hangman_game::screen_clear();
	std::cout<<"   WELCOME TO HANGMAN GAME!\n";
	hangman_game::p_height = x;
	hangman_game::p_width = y;
	for(int i = 0; i < hangman_game::p_height; i++)
	{
		hangman_game::cordinate(0,i+1);
		for(int j = 0; j < hangman_game::p_width; j++)
		{
			if((i == 0 && j == hangman_game::p_width - 1) || (i == hangman_game::p_height - 1 && j == hangman_game::p_width - 1) || (i == hangman_game::p_height - 1 && j == 0) || (i == 0 && j == 0))
			{
				std::cout<<"+";
			}
			else if(j == 0 || j == hangman_game::p_width - 1)
			{
				std::cout<<"|";
			}
			else if((i == 0 && j != 0) || (i == hangman_game::p_height - 1 && j != 0))
			{
				std::cout<<"-";
			}
			else
			{
				std::cout<<" ";
			}
		}
		hangman_game::cordinate(0,i+1);
	}
}


void hangman_game::secret_word_set(std::string word)
{
	hangman_game::secret_word = word;
}


void hangman_game::start_playing()
{
	char terminate;
	do
	{
		hangman_game::hangman_place();
		hangman_game::player_choice_set();
		if(hangman_game::secret_word.length() != 0)
		{
			int incorrect_char = 0,char_position;
			std::string correct_str, entered_str;
			char entered_char;
			hangman_game::cordinate(0,hangman_game::p_height+7);
			std::cout<<"WORD : ";
			for(int i = 1; i <= hangman_game::secret_word.length(); i++)
			{
				std::cout<<" _";
			}
			hangman_game::cordinate(0,hangman_game::p_height+9);
			std::cout<<"Guess the above word of "<<hangman_game::secret_word.length()<<" characters";
			hangman_game::cordinate(0,hangman_game::p_height+10);
			std::cout<<"Enter character by character(PRESS ENTER TO EXIT):";
			while(true)
			{
				hangman_game::cordinate(int(2*(entered_str.length())+1),int(hangman_game::p_height+12));
				entered_char = _getch();
				if((entered_str.find(tolower(entered_char)) != std::string::npos) || entered_char == ' ')
				{
					continue;
				}
				else if(entered_char == '\r')
				{
					hangman_game::cordinate(0,hangman_game::p_height+14);
					std::cout<<"CANCELLED!";
					break;
				}
				else if((entered_char >= 'a' && entered_char <= 'z') || (entered_char >= 'A' && entered_char <= 'Z'))
				{
					entered_str += tolower(entered_char); 
					std::cout<<entered_char;
					if(hangman_game::secret_word.find(tolower(entered_char)) != std::string::npos)
					{
						char_position = hangman_game::secret_word.find(tolower(entered_char));
						while(char_position != std::string::npos)
						{
							correct_str += tolower(entered_char);
							hangman_game::cordinate(int(2*(char_position)+8),int(hangman_game::p_height+7));
							std::cout<<static_cast<char>(tolower(entered_char));
							hangman_game::cordinate(int(entered_str.length()+2),int(hangman_game::p_height+12));
							char_position = hangman_game::secret_word.find(tolower(entered_char),char_position + 1);
						}
						if(hangman_game::secret_word.length() == correct_str.length())
						{
							hangman_game::cordinate(0,hangman_game::p_height+14);
							if(hangman_game::player_choice == 1)
							{
								std::cout<<"  GUESSING PLAYER WIN!!!";
							}
							else
							{
								std::cout<<"  CONGRATS,YOU WIN!!!";
							}
							hangman_game::cordinate(0,hangman_game::p_height+18);
							break;
						}
						
					}
					else
					{
						incorrect_char++;
						if(incorrect_char == 1)
						{
							hangman_game::cordinate(int(hangman_game::p_width/2),int(hangman_game::p_height/hangman_game::p_height + 1));
							std::cout<<"|";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 2)
						{
							hangman_game::cordinate(int(hangman_game::p_width/2),int(hangman_game::p_height/hangman_game::p_height+2));
							std::cout<<"0";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 3)
						{
							hangman_game::cordinate(int(hangman_game::p_width/2),int(hangman_game::p_height/hangman_game::p_height + 3));
							std::cout<<"|";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 4)
						{
							hangman_game::cordinate(int((hangman_game::p_width/2)-1),int(hangman_game::p_height/hangman_game::p_height + 3));
							std::cout<<"/";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 5)
						{
							hangman_game::cordinate(int((hangman_game::p_width/2)+1),int(hangman_game::p_height/hangman_game::p_height + 3));
							std::cout<<"\\";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 6)
						{
							hangman_game::cordinate(int((hangman_game::p_width/2)-1),int(hangman_game::p_height/hangman_game::p_height + 4));
							std::cout<<"/";
							hangman_game::cordinate(int(entered_str.length()+7),int(hangman_game::p_height + 12));
						}
						else if(incorrect_char == 7)
						{
							hangman_game::cordinate(int((hangman_game::p_width/2)+1),int(hangman_game::p_height/hangman_game::p_height + 4));
							std::cout<<"\\";					
							hangman_game::cordinate(int(0),int(hangman_game::p_height + 14));
							if(hangman_game::player_choice == 1)
							{
								std::cout<<"  SECRET-SET PLAYER WIN!!!";
								hangman_game::cordinate(0,hangman_game::p_height+16);
								std::cout<<"The word is '"<<hangman_game::secret_word<<"'.";
							}
							else
							{
								std::cout<<"  YOU LOSS!!!";
								hangman_game::cordinate(0,hangman_game::p_height+16);
								std::cout<<"The word is '"<<hangman_game::secret_word<<"'.";
							}
							hangman_game::cordinate(0,hangman_game::p_height+18);
							break;
						}
					}	
				}
			}	
		}
		else
		{
			std::cout<<"SORRY, UNABLE TO GENERATE SECRET WORD FOR YOU !!!????";
		}
		std::cout<<" Play again(y/n)?: ";
		termination:
		terminate = _getch();
		if(terminate == 'y' || terminate == 'Y' || terminate == 'n' || terminate == 'N')
		{
			std::cout<<terminate;
		}
		else
		{
			goto termination;
		}	
	}while(terminate == 'y' || terminate == 'Y');	
}


void hangman_game::player_choice_set()
{
	std::string choice_disp;
	hangman_game::secret_word = "";
	hangman_game::cordinate(0,hangman_game::p_height+1);
	std::cout<<"HOW DO YOU LIKE TO PLAY:";
	hangman_game::cordinate(0,hangman_game::p_height+2);
	std::cout<<"1. Player To Player.";
	hangman_game::cordinate(0,hangman_game::p_height+3);
	std::cout<<"2. Player To Computer.";
	hangman_game::cordinate(0,hangman_game::p_height+4);
	std::cout<<"Choice(PRESS ENTER AFTER CHOICE): ";
	while(true)
	{
		char entered_choice = _getch();
		choice_disp += std::to_string(entered_choice - '0');
		if(choice_disp.length() == 1)
		{
			if(entered_choice - '0' == 1 || entered_choice - '0' == 2)
			{
				hangman_game::player_choice = entered_choice - '0';
				hangman_game::cordinate(34,hangman_game::p_height+4);
				std::cout<<hangman_game::player_choice;
			}
			else
			{
				choice_disp = "";
				continue;
			}
		}
		else if(choice_disp.length() == 0)
		{
			hangman_game::player_choice = 0;
			choice_disp = "";
			hangman_game::cordinate(35,hangman_game::p_height+4);
		}
		else if(entered_choice == '\r')
		{
			if(stoi(choice_disp) == 1)
			{
				hangman_game::cordinate(0,hangman_game::p_height+5);
				std::cout<<" Enter secret word(HIDDEN): ";
				char read;
				while(true)
				{
					read = _getch();
					if((read >= 'a' && read <= 'z') || (read >= 'A' && read <= 'B'))
					{
						hangman_game::secret_word += tolower(read);
					}
					else if(read == '\r')
					{
						if(hangman_game::secret_word.length() == 0)
						{
							hangman_game::secret_word = "";
							continue;
						}
						else
						{
							hangman_game::cordinate(0,hangman_game::p_height+6);
							break;
						}	
					}
					else if(read == '\b')
					{
						if(hangman_game::secret_word.length() > 0)
						{
							hangman_game::secret_word.pop_back();
						}
						else
						{
							continue;
						}
						
					}
					else
					{
						continue;
					}	
				}
				break;
			}
			else if(stoi(choice_disp) == 2)
			{
				hangman_game::secret_word_set(hangman_game::random_word_gen_from_file());
				hangman_game::cordinate(0,hangman_game::p_height+6);
				break;
			}
		}
		else if(entered_choice == '\b')
		{
			choice_disp = "";
			hangman_game::cordinate(34,hangman_game::p_height+4);
			std::cout<<" ";
			hangman_game::cordinate(34,hangman_game::p_height+4);
		}
		else
		{
			choice_disp = "";
			continue;
		}
	}
}


std::string hangman_game::random_word_gen_from_file()
{
	std::ifstream wordfile;
	wordfile.open("secret_words.txt");
	std::vector<std::string> words;
	if(wordfile.is_open())
	{
		std::string read;
		if(wordfile.peek() == EOF)
		{
			wordfile.close();
		}
		else
		{
			while(std::getline(wordfile,read))
			{
				for(char &c : read)
					c = tolower(c);
				words.push_back(read);
			}
			wordfile.close();
		}
		
	}
	
	
	if(words.size() > 0)
	{
		std::random_device r;
		std::mt19937 generate(r());
		std::uniform_int_distribution<int> distribute(0, words.size() - 1);
		return (words[distribute(generate)]);
	}	
	else
	{
		return ("");
	}
	
}