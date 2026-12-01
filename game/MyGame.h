#pragma once

struct CONNECTION
{
	int nEnd;			  // index of the destination node 
	float cost;		  // cost of the transition 
};

struct NODE
{
	CVector pos;		  // 2D position of the node 
	list<CONNECTION> conlist;	  // list of connections 
	bool enabled;	// whether node is used or not

	// variables for Dijkstra's
	float costSoFar;
	int nConnection;
	bool open, closed;
};

struct WALL
{
	vector<CVector> tiles;	// which tiles belong to this wall
};

class CMyGame : public CGame
{
	CSprite m_npc;					// Spider
	CSprite m_gamingSetup;				// Pumpkin
	CSpriteList m_tiles;			// Tiles
	CSpriteList m_nodes;			// Nodes
	static char m_tileLayout[12][21];	// Tiles layout

	vector<NODE> m_graph;
	list<CVector> m_waypoints;

	bool movingWall;
	int selectedWall;
	CVector clickedWallTile;
	CVector currentOffset;

	CSprite startScreen;
	CSprite endScreen;
	vector<WALL> wallList;

	float gameTimer;
	float finalTime;
	float speakTimer;

	CSpriteList floorList;
	CSoundPlayer hyraxSound;

	// my functions
	void UpdatePathfinding();

public:
	CMyGame(void);
	~CMyGame(void);

	// Per-Frame Callback Funtions (must be implemented!)
	virtual void OnUpdate();
	virtual void OnDraw(CGraphics* g);

	// Game Life Cycle
	virtual void OnInitialize();
	virtual void OnDisplayMenu();
	virtual void OnStartGame();
	virtual void OnStartLevel(Sint16 nLevel);
	virtual void OnGameOver();
	virtual void OnTerminate();

	// Keyboard Event Handlers
	virtual void OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode);
	virtual void OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode);

	// Mouse Events Handlers
	virtual void OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle);
	virtual void OnLButtonDown(Uint16 x,Uint16 y);
	virtual void OnLButtonUp(Uint16 x,Uint16 y);
	virtual void OnRButtonDown(Uint16 x,Uint16 y);
	virtual void OnRButtonUp(Uint16 x,Uint16 y);
	virtual void OnMButtonDown(Uint16 x,Uint16 y);
	virtual void OnMButtonUp(Uint16 x,Uint16 y);
};
