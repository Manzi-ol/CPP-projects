#ifndef TTT_H
#define TTT_H

class ttt
{
	int posX;
	int posY;
	
	char play_data[3][3] = {'\0'};
	char winner;
	int player1_goals = 0;
	int player2_goals = 0;
	int rounds = 1;
	
	int boardX = 15;
	int boardY = 6;
	
	const int cellWidth = 9;
	const int cellHeight = 5;
	
	const int pitchX = cellWidth + 1;
	const int pitchY = cellHeight + 1;

	
	void coordinate(int x, int y);
	void check_winner();
	void make_board();	
	
	public:
		ttt(int x, int y);
		void start_playing();
};

#endif