#include <iostream>
#include <string.h>
#include "hangman.h"
using namespace std;
int main()
{
	hangman_game obj(5,0);
	obj.start_playing();
	return 0;
}