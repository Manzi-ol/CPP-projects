#ifndef HANGMAN_H
#define HANGMAN_H

#include <string>
class hangman_game
{
	std::string secret_word;
	int p_height, p_width, player_choice, posX = 0, posY = 0;
	void cordinate(int x, int y);
	void screen_clear(int cx = 0, int cy = 0);
	void hangman_place(int x = 7, int y = 13);
	void player_choice_set();
	void secret_word_set(std::string word);	
	std::string random_word_gen_from_file();
	public:
		hangman_game(int sX, int sY);
		void start_playing();	
};
#endif