#pragma once

#include<iostream>
#include<vector>
#include<map>
#include"Speaker.h"
using namespace std;


class speechManager
{

public:
	vector<int> v1;//第一轮选手容器

	vector<int> v2;//第一轮晋级（第二轮参赛）选手容器
	
	vector<int> vVictory;//第二轮晋级（最终冠亚季军）选手容器

	int m_Index;//比赛轮数

	map<int, Speaker> m_Speaker;//编号-选手 键值对

	speechManager();

	void startMenu();
	
	void initSpeech();

	void startSpeech();

	void speechDraw();

	void speechContest();

	void showScore();

	void createSpeaker();

	void saveRecord();

	void loadRecord();


	void exitSystem();

	void showRecord();

	void clearRecord();

	~speechManager();

private:
	bool fileIsEmpty;

	map<int, vector<string>> m_Record;
};