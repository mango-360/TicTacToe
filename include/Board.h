#pragma once

#include "Engine.h"
#include "Presenter.h"

class Board
{
public:
	Board();
	~Board();

	void init();
	void update();
	void draw();
	void destroy();

	int m_winner;

private:
	const int DIMENSIONS = 270;
	const int OFFSET = 50;

	SDL_Texture* m_background;
	Drawable m_circle;
	Drawable m_cross;
	DrawableWithSrc m_playerOnTurnView;

	int m_playerOnTurn;

	pair<SDL_Rect, int> board[3][3];

	bool checkWin(int playerOnTurn);
	bool checkForDraw();
};