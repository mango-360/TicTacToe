#include "Board.h"
#include "InputManager.h"
#include "SoundManager.h"
#include "World.h"

extern World world;

Board::Board()
{
}

Board::~Board()
{
}

void Board::init()
{
	string configFile = "board.txt";
	
	string tmp, backgroundImg, cross, circle, playerOnTurn;

	fstream stream;

	stream.open(CONFIG_FOLDER + configFile);

	stream >> tmp >> backgroundImg;

	stream >> tmp >> circle;
	stream >> tmp >> m_circle.rect.x >> m_circle.rect.y >> m_circle.rect.w >> m_circle.rect.h;
	
	stream >> tmp >> cross;
	stream >> tmp >> m_cross.rect.x >> m_cross.rect.y >> m_cross.rect.w >> m_cross.rect.h;

	stream >> tmp >> playerOnTurn;
	stream >> tmp >> m_playerOnTurnView.rect.x >> m_playerOnTurnView.rect.y >> m_playerOnTurnView.rect.w >> m_playerOnTurnView.rect.h;
	
	stream.close();

	m_background = loadTexture(backgroundImg);
	m_circle.texture = loadTexture(circle);
	m_cross.texture = loadTexture(cross);
	m_playerOnTurnView.texture = loadTexture(playerOnTurn);

	m_playerOnTurnView.srcRect.x = 0;
	m_playerOnTurnView.srcRect.y = m_playerOnTurnView.rect.h;
	m_playerOnTurnView.srcRect.w = m_playerOnTurnView.rect.w;
	m_playerOnTurnView.srcRect.h = m_playerOnTurnView.rect.h;

	int2 startPos = { 505, 85 };

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			board[i][j].second = 0;
			board[i][j].first = { startPos.x, startPos.y, DIMENSIONS, DIMENSIONS };

			startPos.x += (DIMENSIONS + OFFSET);
		}
		startPos.x = 505;
		startPos.y += (DIMENSIONS + OFFSET);
	}

	m_playerOnTurn = 1;
	m_winner = 0;
}

void Board::update()
{
	if (checkWin(-m_playerOnTurn + 3) || checkForDraw())
	{
		if (!checkForDraw())

		{
			m_winner = -m_playerOnTurn + 3;
		}
		
		SDL_Delay(200);
		
		world.m_stateManager.changeState(GAME_STATE::WIN_SCREEN);
	}

	for(int i = 0; i < 3; i++)
	{
		for(int j = 0; j < 3; j++)
		{
			if (InputManager::isMousePressed() && isMouseInRect(InputManager::m_mouseCoor, board[i][j].first) && board[i][j].second == 0)
			{
				if (m_playerOnTurn == 1)
				{
					board[i][j].second = 1;
					SoundManager::playSound(O_PLACE);
				}
				else
				{
					board[i][j].second = 2;
					SoundManager::playSound(X_PLACE);
				}

				m_playerOnTurnView.srcRect.y = -m_playerOnTurnView.srcRect.y + m_playerOnTurnView.srcRect.h;

				m_playerOnTurn = -m_playerOnTurn + 3;
				break;
			}
		}
	}
}

void Board::draw()
{
	drawObject(m_background);
	drawObject(m_playerOnTurnView);

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (board[i][j].second == 1) 
			{
				m_circle.rect = board[i][j].first;
				drawObject(m_circle);
			}
			if (board[i][j].second == 2)
			{
				m_cross.rect = board[i][j].first;
				drawObject(m_cross);
			}
		}
	}
}

void Board::destroy()
{
	SDL_DestroyTexture(m_background);
}

bool Board::checkWin(int playerOnTurn)
{
	for(int i = 0; i < 3; i++)
	{
		if (board[i][0].second == playerOnTurn && board[i][0].second == board[i][1].second && board[i][1].second == board[i][2].second)
			return true;
		if (board[0][i].second == playerOnTurn && board[0][i].second == board[1][i].second && board[1][i].second == board[2][i].second)
			return true;
	}

	if (board[0][0].second == playerOnTurn && board[0][0].second == board[1][1].second && board[1][1].second == board[2][2].second)
		return true;
	if (board[0][2].second == playerOnTurn && board[0][2].second == board[1][1].second && board[1][1].second == board[2][0].second)
		return true;

	return false;
}

bool Board::checkForDraw()
{
	for(int i = 0; i < 3; i++)
	{
		for(int j = 0; j < 3; j++)
		{
			if (board[i][j].second == 0)
				return false;
		}
	}

	return true;
}