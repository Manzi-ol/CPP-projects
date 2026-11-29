#include "ttt.h"
#include <iostream>
#include <windows.h>
#include <conio.h>

ttt::ttt(int x, int y)
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	if(GetConsoleScreenBufferInfo(h,&info))
	{
		ttt::posX = info.dwCursorPosition.X + x;
		ttt::posY = info.dwCursorPosition.Y + y;	
	}
}

void ttt::coordinate(int x, int y)
{
	HANDLE hi = GetStdHandle(STD_INPUT_HANDLE);
	HANDLE ho = GetStdHandle(STD_OUTPUT_HANDLE);
	
	DWORD mode;
	GetConsoleMode(hi, &mode);
	
	mode |= ENABLE_MOUSE_INPUT;
	mode &= ~ENABLE_QUICK_EDIT_MODE;
	mode |= ENABLE_EXTENDED_FLAGS;
	
	SetConsoleMode(hi, mode);
	
	COORD pos = {(SHORT)(ttt::posX + x),(SHORT)(ttt::posY + y)};
	SetConsoleCursorPosition(ho,pos);
}

void ttt::make_board()
{	
	for(int row = 0; row < 3 * ttt::cellHeight + 4 ; row++)
	{
		ttt::coordinate(ttt::boardX, ttt::boardY + row);
		for(int col = 0; col < 3 * ttt::cellWidth + 4; col++)
		{
			if(row == 0 || row == ttt::pitchY || row == ttt::pitchY * 2 || row == ttt::pitchY * 3)
			{
				if(col == 0 || col == ttt::pitchX || col == ttt::pitchX * 2 || col == ttt::pitchX * 3)
				{
					std::cout<<"+";
				}
				else
				{
					std::cout<<"-";
				}
			}
			else
			{
				if(col == 0 || col == ttt::pitchX || col == ttt::pitchX * 2 || col == ttt::pitchX * 3)
				{
					std::cout<<"|";
				}
				else
				{
					std::cout<<" ";
				}
			}
			
		}
	}
}

void ttt::start_playing()
{
	ttt::coordinate(0,0);
	
	HANDLE ho = GetStdHandle(STD_OUTPUT_HANDLE);
	HANDLE hi = GetStdHandle(STD_INPUT_HANDLE);
	INPUT_RECORD event;
	DWORD eventsRead;
	CONSOLE_CURSOR_INFO ci;
	
	std::cout<<"          WELCOME TO TIC-TAC-TOE GAME - XO (PVP MODE)";
	ttt::coordinate(0,2);
	std::cout<<"                             ROUND ";
	ttt::coordinate(3,4);
	std::cout<<"Player 1(X): "<<ttt::player1_goals<<" goal(s)                Player 2(O): "<<ttt::player2_goals<<" goal(s)";
	STARTING:
		ttt::coordinate(35,2);
		std::cout<<ttt::rounds;
		ttt::coordinate(0,4);
		std::cout<<"->";
		ttt::make_board();
		
		int player_ind = 1;
		char answer, response;
		while (true)
		{
			GetConsoleCursorInfo(ho,&ci);
			ci.bVisible = FALSE;
			SetConsoleCursorInfo(ho,&ci);
			
			if(!ReadConsoleInput(hi,&event,1,&eventsRead))
				break;
			else if(eventsRead == 0)
				continue;
			else if(event.EventType == MOUSE_EVENT)
			{
				MOUSE_EVENT_RECORD mouse = event.Event.MouseEvent;
				if(mouse.dwEventFlags == 0 && (mouse.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
				{	
					int mouseX = mouse.dwMousePosition.X;
					int mouseY = mouse.dwMousePosition.Y;
					
					int relativeX = mouseX - (boardX + 1 + ttt::posX);
					int relativeY = mouseY - (boardY + 1 + ttt::posY);
					
					int col = relativeX / pitchX;
					int row = relativeY / pitchY;
					
					ttt::coordinate(boardX + (pitchX * col + pitchX / 2), boardY + (pitchY * row + pitchY / 2));
					if(relativeX >= 0 && relativeY >= 0 && row < 3 && col < 3 && relativeX % pitchX < cellWidth && relativeY % pitchY < cellHeight)
					{
						if(col == 0 && row == 0)
						{
							if(ttt::play_data[0][0] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[0][0] = 'X';
									std::cout<<ttt::play_data[0][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER1:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER1;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE1:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE1;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[0][0] = 'O';
									std::cout<<ttt::play_data[0][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER2:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER2;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE2:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE2;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 0 && row == 1)
						{
							if(ttt::play_data[1][0] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[1][0] = 'X';
									std::cout<<ttt::play_data[1][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER3:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER3;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE3:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE3;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[1][0] = 'O';
									std::cout<<ttt::play_data[1][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER4:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER4;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE4:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE4;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 0 && row == 2)
						{
							if(ttt::play_data[2][0] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[2][0] = 'X';
									std::cout<<ttt::play_data[2][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER5:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER5;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE5:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE5;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[2][0] = 'O';
									std::cout<<ttt::play_data[2][0];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER6:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER6;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE6:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE6;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 1 && row == 0)
						{
							if(ttt::play_data[0][1] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[0][1] = 'X';
									std::cout<<ttt::play_data[0][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER7:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER7;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE7:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE7;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[0][1] = 'O';
									std::cout<<ttt::play_data[0][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER8:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER8;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE8:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE8;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 1 && row == 1)
						{
							if(ttt::play_data[1][1] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[1][1] = 'X';
									std::cout<<ttt::play_data[1][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER9:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER9;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE9:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE9;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[1][1] = 'O';
									std::cout<<ttt::play_data[1][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER10:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER10;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE10:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE10;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 1 && row == 2)
						{
							if(ttt::play_data[2][1] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[2][1] = 'X';
									std::cout<<ttt::play_data[2][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER11:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER11;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE11:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE11;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[2][1] = 'O';
									std::cout<<ttt::play_data[2][1];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER12:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER12;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE12:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE12;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 2 && row == 0)
						{
							if(ttt::play_data[0][2] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[0][2] = 'X';
									std::cout<<ttt::play_data[0][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER13:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER13;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE13:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE13;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[0][2] = 'O';
									std::cout<<ttt::play_data[0][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER14:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER14;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE14:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE14;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
						else if(col == 2 && row == 1)
						{
							if(ttt::play_data[1][2] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[1][2] = 'X';
									std::cout<<ttt::play_data[1][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER15:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER15;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE15:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE15;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[1][2] = 'O';
									std::cout<<ttt::play_data[1][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER16:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER16;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE16:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE16;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
							
						}
						else if(col == 2 && row == 2)
						{
							if(ttt::play_data[2][2] == '\0')
							{
								if(player_ind % 2 != 0)
								{
									ttt::play_data[2][2] = 'X';
									std::cout<<ttt::play_data[2][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::player1_goals++;
										ttt::coordinate(16,4);
										std::cout<<ttt::player1_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 1 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER17:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER17;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE17:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE17;
												}
										}
										else
										{
											ttt::coordinate(0,4); 
											std::cout<<"  ";
											ttt::coordinate(38,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
								else
								{
									ttt::play_data[2][2] = 'O';
									std::cout<<ttt::play_data[2][2];
									player_ind++;
									if((ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[0][1] && ttt::play_data[0][1] == ttt::play_data[0][2]) ||
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][0] && ttt::play_data[1][0] == ttt::play_data[2][0]) || 
										(ttt::play_data[0][0] != '\0' && ttt::play_data[0][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[1][0] != '\0' && ttt::play_data[1][0] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[1][2]) ||
										(ttt::play_data[2][0] != '\0' && ttt::play_data[2][0] == ttt::play_data[2][1] && ttt::play_data[2][1] == ttt::play_data[2][2]) ||
										(ttt::play_data[0][1] != '\0' && ttt::play_data[0][1] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][1]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][1] && ttt::play_data[1][1] == ttt::play_data[2][0]) ||
										(ttt::play_data[0][2] != '\0' && ttt::play_data[0][2] == ttt::play_data[1][2] && ttt::play_data[1][2] == ttt::play_data[2][2]))
									{
										ttt::winner = 'O';
										ttt::player2_goals++;
										ttt::coordinate(54,4);
										std::cout<<ttt::player2_goals;
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
										std::cout<<"Player 2 won this round.";
										ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
										std::cout<<"Do you want to play another round (y/n): ";
										ANSWER18:
											GetConsoleCursorInfo(ho,&ci);
											ci.bVisible = TRUE;
											SetConsoleCursorInfo(ho,&ci);
											answer = _getch();
											if(answer == 'y' || answer == 'Y')
											{
												ttt::rounds++;
												DWORD written;
												FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
												for(int i = 0; i < 3; i++)
												{
													for(int j = 0; j < 3; j++)
													{
														ttt::play_data[i][j] = '\0';
													}
												}
												goto STARTING;
											}
											else if(answer == 'n' || answer == 'N')
											{
												std::cout<<answer;
												if(ttt::player1_goals > ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
												}
												else if(ttt::player1_goals < ttt::player2_goals)
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
												}
												else
												{
													ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
													std::cout<<"EQUAL GOALS, NO WINNER!";
												}
												break;
											}
											else
											{
												goto ANSWER18;
											}
									}
									else
									{
										bool full = true;
										for (int i = 0; i < 3; i++)
										{
											for(int j = 0; j < 3; j++)
											{
												if(ttt::play_data[i][j] == '\0')
												{
													full = false;
												}
											}
										}
										if(full == true)
										{
											
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 2);
											std::cout<<"None of you won this round.";
											ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 4);
											std::cout<<"Do you want to play another round (y/n): ";
											RESPONSE18:
												GetConsoleCursorInfo(ho,&ci);
												ci.bVisible = TRUE;
												SetConsoleCursorInfo(ho,&ci);
												response = _getch();
												if(response == 'y' || response == 'Y')
												{
													ttt::rounds++;
													DWORD written;
													FillConsoleOutputCharacter(ho, ' ', 1000000, {(SHORT)ttt::posX,(SHORT)(ttt::posY + 5)}, &written);
													for(int i = 0; i < 3; i++)
													{
														for(int j = 0; j < 3; j++)
														{
															ttt::play_data[i][j] = '\0';
														}
													}
													goto STARTING;
												}
												else if(response == 'n' || response == 'N')
												{
													std::cout<<response;
													if(ttt::player1_goals > ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 1 with "<<ttt::player1_goals<<" goal(s)";
													}
													else if(ttt::player1_goals < ttt::player2_goals)
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"Winner is PLAYER 2 with "<<ttt::player2_goals<<" goal(s)";
													}
													else
													{
														ttt::coordinate(ttt::boardX,ttt::boardY +3 * ttt::pitchY + 6);
														std::cout<<"EQUAL GOALS, NO WINNER!";
													}
													break;
												}
												else
												{
													goto RESPONSE18;
												}
										}
										else
										{
											ttt::coordinate(38,4); 
											std::cout<<"  ";
											ttt::coordinate(0,4); 
											std::cout<<"->";
											continue;
										}
									}
								}
							}
							else
							{
								continue;
							}
						}
					}
				}
			}
		}	
}
