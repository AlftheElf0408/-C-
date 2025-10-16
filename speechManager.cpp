#include<iostream>
#include"speechManager.h"

using namespace std;

speechManager::speechManager()
{

};

speechManager::~speechManager()
{

};

void speechManager::startMenu()
{
	cout << "****************************" << endl;
	cout << "********1.开始演讲比赛******" << endl;
	cout << "********2.查看往届记录******" << endl;
	cout << "********3.清空比赛记录******" << endl;
	cout << "********0.退出比赛程序******" << endl;
	cout << "****************************" << endl;

}