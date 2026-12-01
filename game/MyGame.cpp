#include "stdafx.h"
#include "MyGame.h"

#pragma warning (disable: 4244)

char CMyGame::m_tileLayout[12][21] =
{
	// each tile is 64x64 pixels
	"XXXXXXXXXXXXXXXXXXXX",
	"X                  X",
	"X      XXX         X",
	"X                  X",
	"X                  X",
	"X        XX        X",
	"X                  X",
	"X           X      X",
	"X           X      X",
	"X           X      X",
	"X                  X",
	"XXXXXXXXXXXXXXXXXXXX",
};

CMyGame::CMyGame(void) :
	m_npc(544, 96, 64, 64, 0),
	m_gamingSetup(-100, -100, "gaming.png", 0)
{
	m_npc.LoadAnimation("hyrax.png", "walk", CSprite::Sheet(4, 2).Col(0).From(0).To(1));
	m_npc.LoadAnimation("hyrax.png", "idle", CSprite::Sheet(4, 2).Col(2).From(0).To(1));
	m_npc.SetAnimation("idle", 2);

	// create graph structure - nodes 
	// using a loop, to create a node in the middle of every tile
	int tileSize = 64;	// each tile on the map is 64x64 pixels
	float posX;	// x coord of the middle of the tile
	float posY;	// y coord of the middle of the tile
	bool enabled;

	for (int y = 0; y < 12; y++)	// loop through every tile, the tile map is 12 tiles tall
	{
		for (int x = 0; x < 20; x++)	// loop through every tile, the tile map is 20 tiles wide
		{
			posX = x * tileSize + tileSize / 2;	// x * tile size finds the left of that tile, adding half the tile size gives the middle
			posY = y * tileSize + tileSize / 2;	// y * tile size finds the bottom of that tile, adding half the tile size gives the middle

			if (m_tileLayout[y][x] == 'X')	// if there is a wall on that tile, set enabled to false, so the node won't be used for pathfinding
			{
				enabled = false;
			}
			else
			{
				enabled = true;	// if there is no wall there set the node to enabled so that it is used during pathfinding
			}

			// adding node to graph
			m_graph.push_back(NODE{CVector(posX, posY), {}, enabled});
		}
	}

	// create graph structure - connections 
	// using a loop to automatically generate connections
	int index;	// the index for the node we're making connections for
	int r;	// index for the node to the right of our current node we're looking at
	int a;	// index for the node above our current node we're looking at
	float dist;	// distance between nodes, used for the 

	for (int y = 0; y < 12; y++)	// loop through every tile, the tile map is 12 tiles tall
	{
		for (int x = 0; x < 20; x++)	// loop through every tile, the tile map is 20 tiles wide
		{
			// Since the example game we did in class creates a two way connection so the NPC can travel both ways across connections
			// I only need to create connections for 2 sides of each node, since if I did all sides, I would create multiple of the same connection
			// In this case I choose to do connections for the right and above each node
			// find node index
			index = y * 20 + x;	// because my tiles go from left to right, starting in the bottom left, each row going up is 20 more than the row below it

			// right connection
			if (x < 19)	// only connect right if x < 19, because there are 20 tiles horizontally, which would be from 0-19 and there is no node to the right of the very right tiles
			{
				r = index + 1;	// index for the node right of this node
				dist = Distance(m_graph[index].pos, m_graph[r].pos);	// can find the position of each node with their index in the graph we made and the pos variable each node has thanks to the NODE structure

				// creating connections both ways
				m_graph[index].conlist.push_back(CONNECTION{r, dist});	// create connection from the node we're looking at to the node to it's right
				m_graph[r].conlist.push_back(CONNECTION{index, dist});	// node in the opposite direction of the line above (node to the right of this one, connecting to this one)
			}

			// above connection
			if (y < 11)	// only connect right if y < 11, because there are 12 tiles vertically, which would be from 0-11 and there is no node above of the very top tiles
			{
				a = index + 20;	// index for the node above of this node
				dist = Distance(m_graph[index].pos, m_graph[a].pos);	// can find the position of each node with their index in the graph we made and the pos variable each node has thanks to the NODE structure

				// creating connections both ways
				m_graph[index].conlist.push_back(CONNECTION{ a, dist });	// create connection from the node we're looking at to the node above it
				m_graph[a].conlist.push_back(CONNECTION{ index, dist });	// node in the opposite direction of the line above (node to the right of this one, connecting to this one)
			}
		}
	}
}

CMyGame::~CMyGame(void)
{
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	// if you're in game over mode, every few seconds a hyrax sound will play
	if (IsGameOverMode())
	{
		speakTimer -= GetDeltaTime() / 1000.0f;
		if (speakTimer <= 0)
		{
			// 1% chance the hyrax will do a murloc impression
			if (rand() % 100 == 0)
			{
				hyraxSound.Play("Mrglglr.wav");
			}
			else // 99% chance it just plays a random hyrax sound
			{
				int randNum = rand() % 5;
				if(randNum == 0)
					hyraxSound.Play("Awa.wav");
				else if (randNum == 1)
					hyraxSound.Play("Awawa.wav");
				else if (randNum == 2)
					hyraxSound.Play("WaAwawa.wav");
				else if (randNum == 3)
					hyraxSound.Play("wa.wav");
				else
					hyraxSound.Play("Wah.wav");
			}
			// reset the speak timer, hyrax makes a sound every 5-10 seconds
			speakTimer = 5 + rand() % 5;
		}
	}

	if (IsMenuMode())
	{
		// if you are in the start menu, press h to start the game
		if (IsKeyDown(SDLK_h))
		{
			hyraxSound.Play("wa.wav");	// play sound effect
			startScreen.ClearImage();	// remove start screen
			StartGame();	// exits the menu mode and starts the game mode
		}
	}
	if (!IsMenuMode()&&!IsGameOverMode()) // if not in menu mode or game over mode - Game is running
	{
		Uint32 t = GetTime();
		gameTimer = t;

		// check if you have lost the game - creature has reached objective
		if (m_npc.HitTest(&m_gamingSetup))
		{
			finalTime = gameTimer;	// set final time, this acts as your score, as you want to defend your gaming set up for as long as possible
			hyraxSound.Play("Awawa.wav");
			speakTimer = 5 + rand() % 5;	// set speak timer, as when on the game over screen, random sounds will play at random intervals
			GameOver();
		}

		// NPC: follow the waypoints
		if (!m_waypoints.empty())
		{
			// If NPC not moving, start moving to the first waypoint
			if (m_npc.GetSpeed() < 1)
			{
				m_npc.SetSpeed(200);
				if(m_npc.GetCurrentAnimation() != "walk")
					m_npc.SetAnimation("walk", 4);
				m_npc.SetDirection(m_waypoints.front() - m_npc.GetPosition());
				m_npc.SetRotation(m_npc.GetDirection() - 90);
			}

			// Passed the waypoint?
			CVector v = m_waypoints.front() - m_npc.GetPosition();
			if (Dot(m_npc.GetVelocity(), v) < 0)
			{
				// Stop movement
				m_waypoints.pop_front();
				// only stop if waypoints is empty, because if not, walk animation is reset everytime the creature walks over a node
				if (m_waypoints.empty())
				{
					m_npc.SetAnimation("idle", 2);
					m_npc.SetVelocity(0, 0);
					m_npc.SetRotation(0);
				}
				else
				{
					m_npc.SetDirection(m_waypoints.front() - m_npc.GetPosition());
					m_npc.SetRotation(m_npc.GetDirection() - 90);
				}
			}
		}

		m_npc.Update(t);
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	floorList.for_each(&CSprite::Draw, g);
	// code for drawing the nodes and connections - hidden for the actual game - used for debugging
	//for (NODE n : m_graph)
		//for (CONNECTION c : n.conlist)
			//g->DrawLine(n.pos, m_graph[c.nEnd].pos, CColor::Black());
	//m_nodes.for_each(&CSprite::Draw, g);
	m_tiles.for_each(&CSprite::Draw, g);
	m_gamingSetup.Draw(g);
	m_npc.Draw(g);

	*g << font(28) << color(CColor::White()) << xy(480, 743) << "Timer: " << (int)(gameTimer / 60000) << " minutes " << (int)((gameTimer / 1000) - (((int)(gameTimer / 60000)) * 60)) << " seconds";

	endScreen.Draw(g);
	startScreen.Draw(g);

	// if game over show the following text
	if (IsGameOverMode())
	{
		*g << font(60) << color(CColor::Blue()) << center << top << "You defended your gaming setup for:\n" << (int)(finalTime / 60000) << " minutes " << (int)((finalTime / 1000) - (((int)(finalTime / 60000)) * 60)) << " seconds";
		*g << font(60) << color(CColor::Red()) << center << bottom << "Press F2 to restart";
	}
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	// set my start and end screens
	startScreen.LoadImage("startScreen.png");
	startScreen.SetPos(640, 384);
	endScreen.LoadImageW("endScreen.png");
	endScreen.SetPos(640, 384);

	// place pumpkin
	m_gamingSetup.SetPos(CVector(224, 416));

	// set player pos
	m_npc.SetPos(CVector(1120, 352));

	// Create Nodes
	int i = 0;
	for (NODE n : m_graph)
	{
		stringstream s;
		s << i++;
		m_nodes.push_back(new CSpriteOval(n.pos, 12, CColor::White(), CColor::Black(), 0));
		m_nodes.push_back(new CSpriteText(n.pos, "arial.ttf", 14, s.str(), CColor::Black(), 0));
	}

	// Create floor
	for (int y = 0; y < 12; y++)	// loop through every tile, the tile map is 12 tiles tall
	{
		for (int x = 0; x < 20; x++)	// loop through every tile, the tile map is 20 tiles wide
		{
			// for every tile, create a floor tile on the tile
			CSprite* floorTile = new CSprite(x * 64.f + 32.f, y * 64.f + 32.f, "floorTile.bmp", GetTime());
			floorList.push_back(floorTile);
		}
	}

	// Create Wall Tiles
	for (int y = 0; y < 12; y++)
		for (int x = 0; x < 20; x++)
		{
			if (m_tileLayout[y][x] == ' ')
				continue;

			int nTile = 5;
			bool hasEmptyNeighbour = false;

			// check tile below
			if (y > 0 && m_tileLayout[y - 1][x] == ' ')
			{
				nTile -= 3;
				hasEmptyNeighbour = true;
			}
			
			// check tile above
			if (y < 11 && m_tileLayout[y + 1][x] == ' ')
			{
				nTile += 3;
				hasEmptyNeighbour = true;
			}

			// check tile left
			if (x > 0 && m_tileLayout[y][x - 1] == ' ')
			{
				nTile--;
				hasEmptyNeighbour = true;
			}

			// check tile right
			if (x < 19 && m_tileLayout[y][x + 1] == ' ')
			{
				nTile++;
				hasEmptyNeighbour = true;
			}

			// only check diagonals if neighbouring tiles are walls
			if (nTile == 5 && !hasEmptyNeighbour)
			{
				if (nTile == 5 && x > 0 && y > 0 && m_tileLayout[y - 1][x - 1] == ' ') nTile = 14;
				if (nTile == 5 && x < 19 && y > 0 && m_tileLayout[y - 1][x + 1] == ' ') nTile = 13;
				if (nTile == 5 && x > 0 && y < 11 && m_tileLayout[y + 1][x - 1] == ' ') nTile = 11;
				if (nTile == 5 && x < 19 && y < 11 && m_tileLayout[y + 1][x + 1] == ' ') nTile = 10;
			}
			
			nTile--;
			m_tiles.push_back(new CSprite(x * 64.f + 32.f, y * 64.f + 32.f, new CGraphics("tiles.png", 3, 5, nTile % 3, nTile / 3), 0));
		}

	// Creating my WALL structs

	// check which tiles I've already visited, so that I don't create multiple wall structs for the same wall/have overlapping tile info for my walls
	bool visited[12][20] = {};
	// dx and dy represent movement in the directions up, down, left, right
	int dx[] = { 0, 0, -1, 1 };
	int dy[] = { 1, -1, 0, 0 };

	// loop through every tile
	for (int y = 0; y<12; y++)
		for (int x = 0; x < 20; x++)
		{
			// ignore empty or unvisited tiles
			if (m_tileLayout[y][x] == ' ' || visited[y][x])
				continue;

			// create new wall
			WALL newWall;

			// mark this tile as visited
			visited[y][x] = true;

			// prepare to start finding all tiles connected to this wall
			//  using a floodfill type of searching to find all connected tiles
			vector<CVector> pending;	// this vector stores the tiles that we need to check the tiles around, to find connecting tiles for the wall
			pending.push_back(CVector(x, y));

			// search for connected wall tiles
			for (int i = 0; i < pending.size(); i++)
			{
				CVector current = pending[i];	// the current tile in my pending list that we need to check for connecting tiles
				newWall.tiles.push_back(current);	// add this current tile to the walls list of tiles

				// check tiles in all directions
				for (int d = 0; d < 4; d++)
				{
					// nx and ny are the x and y for each direction
					int nx = current.GetX() + dx[d];
					int ny = current.GetY() + dy[d];

					// check boundaries to prevent trying to access a tile outside the tilemap or the unmoveable outer walls
					if (nx <= 0 || nx >= 19 || ny <= 0 || ny >= 11)
						continue;

					// if the tile in that direction is empty or has been visited already, then ignore it and check next direction
					if (m_tileLayout[ny][nx] == ' ' || visited[ny][nx])
						continue;

					// mark this tile as visited and add it to the pending list to search the tiles around this one
					visited[ny][nx] = true;
					pending.push_back(CVector(nx, ny));
				}
			}

			// Wall has been completed, so now add it to our wall list
			wallList.push_back(newWall);
		}
}

bool PathFind(vector<NODE>& graph, int nStart, int nGoal, vector<int>& path)
{
	// create list of open nodes
	list<int> open;

	// mark all nodes as unvisited
	for (NODE& n : graph)
	{
		n.open = false;
		n.closed = false;
		n.costSoFar = 0;
		n.nConnection = -1;
	}

	// open start node
	graph[nStart].open = true;
	graph[nStart].nConnection = -1;
	open.push_back(nStart);

	while (open.size() > 0)
	{
		// select current node
		list<int>::iterator iCurrent = min_element(open.begin(), open.end(), [graph](int i, int j) -> bool {
			return graph[i].costSoFar < graph[j].costSoFar;
			});
		int curNode = *iCurrent;

		// found the goal node?
		if (curNode == nGoal)
			break;

		// for each connection
		for (CONNECTION c : graph[curNode].conlist)
		{
			int endNode = c.nEnd;
			
			// check if this node is disabled
			if (!graph[endNode].enabled)
				continue;

			int newCostSoFar = graph[curNode].costSoFar + c.cost;

			// for open nodes, ignore if the current route worse than the old one
			if (graph[endNode].open && graph[endNode].costSoFar <= newCostSoFar)
				continue;

			// ignore closed nodes
			if (graph[endNode].closed)
				continue;

			// Found a better route!!
			graph[endNode].costSoFar = newCostSoFar;
			graph[endNode].nConnection = curNode;

			// if unvisited yet, add to open list
			if (!graph[endNode].open)
			{
				graph[endNode].open = true;
				open.push_back(endNode);
			}
		}

		// can now close the current graph
		graph[curNode].closed = true;
		open.erase(iCurrent);
	}

	// collect path generated by the data
	if (open.size() < 0)
		return false;

	int i = nGoal;
	while (graph[i].nConnection >= 0)
	{
		path.push_back(i);
		i = graph[i].nConnection;
	}
	path.push_back(i);
	reverse(path.begin(), path.end());
	return true;
}

void CMyGame::UpdatePathfinding()
{
	CVector v = m_gamingSetup.GetPos();

	// find the first node: the closest to the NPC
	vector<NODE>::iterator iFirst = min_element(m_graph.begin(), m_graph.end(), [this](NODE& n1, NODE& n2)->bool {

		// if a node is disabled, it loses the comparison
		if (!n1.enabled) return false;
		if (!n2.enabled) return true;

		return Distance(n1.pos, m_npc.GetPos()) < Distance(n2.pos, m_npc.GetPos());
		});
	int nFirst = iFirst - m_graph.begin();

	// find the last node: the closest to the destination
	vector<NODE>::iterator iLast = min_element(m_graph.begin(), m_graph.end(), [v](NODE& n1, NODE& n2)->bool {

		// if a node is disabled, it loses the comparison
		if (!n1.enabled) return false;
		if (!n2.enabled) return true;

		return Distance(n1.pos, v) < Distance(n2.pos, v);
		});
	int nLast = iLast - m_graph.begin();

	// check if both iLast and IFirst are enabled
	if (!iFirst->enabled && !iLast->enabled)
		return;


	// remove the current way points and reset the NPC
	if (!m_waypoints.empty())
	{
		m_waypoints.clear();
		m_npc.SetVelocity(0, 0);
	}

	// call the path finding algorithm to complete the waypoints
	vector<int> path;
	if (PathFind(m_graph, nFirst, nLast, path))
	{
		for (int i : path)
			m_waypoints.push_back(m_graph[i].pos);
		m_waypoints.push_back(v);
	}
}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	startScreen.SetImage("startScreen.png");	// set the start screen image
	
	endScreen.ClearImage();	// remove end screen image

	// resetting parts of the game, so everything works correctly when a new game is requested (F2 pressed)

	// reset timers
	gameTimer = 0;
	finalTime = 0;

	// set player pos
	m_npc.SetPos(CVector(1120, 352));
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	UpdatePathfinding();
}

// called when a new level started - first call for nLevel = 1
void CMyGame::OnStartLevel(Sint16 nLevel)
{
}

// called when the game is over
void CMyGame::OnGameOver()
{
	endScreen.SetImage("endScreen.png");
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
		NewGame();
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	CVector mouseTile(x/64, y/64);
	CVector moveAmount;
	CVector desiredOffset;
	CVector pumpkinTile = CVector((int)m_gamingSetup.GetX() / 64, (int)m_gamingSetup.GetY() / 64);

	// check if you're moving a wall or not
	if (!movingWall)
		return;

	desiredOffset = mouseTile - clickedWallTile;

	moveAmount = desiredOffset - currentOffset;

	if (moveAmount == CVector(0, 0))
		return;

	// start by setting legalMove to true, if anything stops us from moving there, set this to false (used later to check if I can move the wall or not)
	bool legalMove = true;

	// Go through every tile in the wall I'm moving, to see if where that wall would end up is illegal or not
	for (const CVector& t : wallList[selectedWall].tiles)
	{
		int newX = t.GetX() + moveAmount.GetX();
		int newY = t.GetY() + moveAmount.GetY();

		// check if new position is outside of tilemap, or one of the outer tiles part of the non moveable walls
		if (newX <= 0 || newX >= 19 || newY <= 0 || newY >= 11)
		{
			legalMove = false;
			break;
		}

		// check if new position is on the same tile as the pumkin
		if (newX == pumpkinTile.GetX() && newY == pumpkinTile.GetY())
		{
			legalMove = false;
			break;
		}

		// check if new position is occupied by another wall
		if (m_tileLayout[newY][newX] == 'X')
		{
			// check if that wall is part of the wall we're moving
			bool partOfSameWall = false;
			for (const CVector& otherWall : wallList[selectedWall].tiles)
			{
				// if the wall is part of the wall we're moving
				if (otherWall.GetX() == newX && otherWall.GetY() == newY)
				{
					partOfSameWall = true;
					break;
				}
			}

			// if the wall is not part of the wall we're moving, then it is another wall in our way, so we can't move there
			if (partOfSameWall == false)
			{
				legalMove = false;
				break;
			}
		}
	}

	// code for actually moving my walls
	if (legalMove == true)
	{
		// code for changing the tiles within wallList
		// create a vector for the wall sprites, so we find all the sprites first before we move them, to prevent errors occuring when selecting a tile and moving the mouse into itself
		vector<CSprite*> wallSprites;

		// find all sprites
		for (const CVector& t : wallList[selectedWall].tiles)
		{
			CVector expectedPos = CVector(t.GetX() * 64 + 32, t.GetY() * 64 + 32);
			for (CSprite* wallSprite : m_tiles)
			{
				if (wallSprite->GetPos() == expectedPos)
				{
					wallSprites.push_back(wallSprite);
					break;
				}
			}
		}
		// move all sprites
		for (CSprite* wallSprite : wallSprites)
		{
			wallSprite->SetPosition(wallSprite->GetPosition() + moveAmount * 64);
		}

		// clear old wall
		for (CVector t : wallList[selectedWall].tiles)
		{
			int tempX = t.GetX();
			int tempY = t.GetY();
			m_tileLayout[tempY][tempX] = ' ';
		}

		// set new wall
		for (CVector& t : wallList[selectedWall].tiles)
		{
			t += moveAmount;
			int tempX = t.GetX();
			int tempY = t.GetY();
			m_tileLayout[tempY][tempX] = 'X';
		}
		currentOffset = desiredOffset;
	}
}

void CMyGame::OnLButtonDown(Uint16 x, Uint16 y)
{
	CVector mouseTile = CVector(x / 64, y / 64);

	if (mouseTile.GetX() <= 0 || mouseTile.GetX() >= 19 || mouseTile.GetY() <= 0 || mouseTile.GetY() >= 11)
		return;

	// find if you have right clicked on a wall tile
	// loop through every wall in wallList
	for (int i = 0; i < wallList.size(); i++)
	{
		// loop through every tile in that wall
		for (const CVector& t : wallList[i].tiles)
		{
			// if the tile you clicked on is a tile in this wall
			if (mouseTile == t)
			{
				// set the selected wall to the index in wallList to this wall, set movingWall to true to go into moving wall mode
				selectedWall = i;
				movingWall = true;

				clickedWallTile = t;
				currentOffset = CVector(0, 0);
				return;
			}
		}
	}
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
	if (movingWall == true)
	{
		// update which nodes are disabled and enabled
		for (int y = 0; y < 12; y++)
		{
			for (int x = 0; x < 20; x++)
			{
				int index = y * 20 + x;
				if (m_tileLayout[y][x] == 'X')
					m_graph[index].enabled = false;
				else
					m_graph[index].enabled = true;
			}
		}
		movingWall = false;
		selectedWall = -1;
		UpdatePathfinding();

		// if you place wall on hyrax, hyrax makes a sound
		for (CSprite* wall : m_tiles)
		{
			if (wall->HitTest(&m_npc))
			{
				if (rand() % 100 == 0)
				{
					// 1% chance Brock's murloc impression will go off instead of an awawa
					hyraxSound.Play("Mrglglr.wav");
				}
				else
				{
					int randNum = rand() % 3;
					if (randNum == 0)
						hyraxSound.Play("wa.wav");
					else if (randNum==1)
						hyraxSound.Play("WAH.wav");
					else
						hyraxSound.Play("Awa.wav");
				}
			}
		}
	}
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
	/*	// CODE TO PLACE PUMPKIN ON RIGHT CLICK - USED FOR DEBUGGING
	CVector v(x, y);	// destination

	// check if the move is legal
	if (m_tileLayout[y / 64][x / 64] != ' ')
		return;	// cannot go into wall

	// Place the Pumpkin at the clicked position
	m_gamingSetup.SetPosition(v);

	// pathfinding
	UpdatePathfinding();
	*/
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
