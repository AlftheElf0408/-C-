#include<iostream>
#include"speechManager.h"
using namespace std;


int main()
{
	speechManager sm;

	int choice = 0;

	/*for (map<int, Speaker>::iterator i = sm.m_Speaker.begin(); i != sm.m_Speaker.end(); i++)
		{
			cout << "编号:" << i->first << " " << "姓名:" << i->second.m_Name << " " << "成绩:" << i->second.m_Score[0] << endl;
		}*/

	while (true)
	{
		sm.startMenu();
		
		cout << endl<<"请输入您的选择:" << endl;
		cin >> choice;//接受用户的选项

		switch (choice)
		{
		case 1://开始比赛
			sm.startSpeech();
			break;
		case 2://查看往届记录
			sm.showRecord();
			break;
		case 3://清空比赛记录
			sm.clearRecord();
			break;

		case 0://退出比赛程序
			sm.exitSystem();
			break;
		default:
			system("cls");
			break;
		}
	}


	return 0;
}