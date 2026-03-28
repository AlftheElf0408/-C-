#include<iostream>
#include<algorithm>
#include<deque>
#include<numeric>
#include<fstream>
#include"speechManager.h"

using namespace std;

speechManager::speechManager()
{
	this->initSpeech();

	this->createSpeaker();

	this->loadRecord();
};

speechManager::~speechManager()
{

};

void speechManager::clearRecord()
{
	cout << "确认清空？" << endl;
	cout << "1.确认" << endl;
	cout << "2.返回" << endl;

	int select = 0;
	cin >> select;

	if (select == 1)
	{
		ofstream ofs("speech.csv", ios::trunc);
		ofs.close();

		this->initSpeech();

		this->createSpeaker();

		this->loadRecord();

		cout << "清空成功！" << endl;
	}
}
void speechManager::speechContest()
{
	

	cout << "-----------第" << this->m_Index << "轮比赛正式开始" << endl;

	multimap<double, int, greater<double>> groupScore;//平均分-选手 键值对
	
	int num = 0;

	vector<int> v_Src;

	if (this->m_Index == 1)
	{
		v_Src = v1;
	}
	else
	{
		v_Src = v2;
	}

	for (vector<int>::iterator it = v_Src.begin(); it != v_Src.end(); it++)
	{
		num++;

		deque<double> d;
		for (int i = 0; i < 10; i++)
		{
			double score = (rand() % 401 + 600) / 10.f;
			d.push_back(score);
		}

		sort(d.begin(), d.end(), greater<double>());
		d.pop_front();
		d.pop_back();

		double sum = accumulate(d.begin(), d.end(), 0.0f);
		
		double avg = sum / (double)d.size();

		//每个人平均分
		this->m_Speaker[*it].m_Score[this->m_Index - 1] = avg;

		groupScore.insert(make_pair(avg, *it));

		if (num % 6 == 0)
		{
			cout << "第" << num / 6 << "小组比赛名次：" << endl;
			for (multimap<double, int, greater<double>>::iterator it = groupScore.begin(); it != groupScore.end(); it++)
			{
				cout << "编号：" << it->second << "姓名:" << this->m_Speaker[it->second].m_Name << "成绩：" << this->m_Speaker[it->second].m_Score[this->m_Index - 1] << endl;

			}

			int count = 0;
			//取前三名:
			for (multimap<double, int, greater<double>>::iterator it = groupScore.begin(); it != groupScore.end() && count < 3; it++, count++)
			{
				if (this->m_Index == 1)
				{
					v2.push_back((*it).second);
				}
				else {
					vVictory.push_back((*it).second);
				}
			}

			groupScore.clear();//统计完一组就清了，统计第二组

			cout << endl;
		}
	}

	cout << "-------------------第" << this->m_Index << "轮比赛完毕----------------------" << endl;
	system("pause");
}

void speechManager::initSpeech()
{
	//确保所有容器为空
	this->v1.clear();
	this->v2.clear();
	this->vVictory.clear();
	this->m_Speaker.clear();
	this->m_Record.clear();


	//初始化比赛轮数
	this->m_Index = 1;
}

void speechManager::speechDraw()
{
	cout << "第" << this->m_Index << "轮比赛选手正在抽签" << endl;
	cout << "-----------------------------------------------" << endl;
	cout << "抽签后演讲顺序如下:" << endl;

	if (this->m_Index == 1)
	{
		//第一轮比赛
		random_shuffle(v1.begin(), v1.end());
		for (vector<int>::iterator it = v1.begin(); it != v1.end(); it++)
		{
			cout << *it << " ";
		}

		cout << endl;

	}
	else
	{
		//第二轮比赛
		random_shuffle(v2.begin(), v2.end());
		for (vector<int>::iterator it = v2.begin(); it != v2.end(); it++)
		{
			cout << *it << " ";
		}
		cout << endl;
	}

	cout << "--------------------" << endl;
	system("pause");
	cout << endl;
}


void speechManager::startSpeech()
{
	this->initSpeech();

	this->createSpeaker();

	//第一轮开始比赛
	// 
	//1.抽签
	this->speechDraw();

	//2.比赛
	this->speechContest();

	//3.显示晋级结果
	this->showScore();
	
	//第二轮比赛
	this->m_Index++;

	//1.抽签
	this->speechDraw();

	//2.比赛
	this->speechContest();

	//3.显示最终结果
	this->showScore();

	//保存结果
	this->saveRecord();


}


void speechManager::startMenu()
{
	cout << "****************************" << endl;
	cout << "********1.开始演讲比赛******" << endl;
	cout << "********2.查看往届记录******" << endl;
	cout << "********3.清空比赛记录******" << endl;
	cout << "********0.退出比赛程序******" << endl;
	cout << "****************************" << endl;

};

void speechManager::createSpeaker()
{
	string nameSeed = "ABCDEFGHIJKL";
	for (int i = 0; i < nameSeed.size(); i++) {
		string name = "选手";
		name += nameSeed[i];

		Speaker sp;
		sp.m_Name = name;
		
		for (int i = 0; i < 2; i++) sp.m_Score[i] = 0;
		
		this->v1.push_back(i + 10001);

		this->m_Speaker.insert(make_pair(i + 10001, sp));
	} 
}

void speechManager::showScore()
{
	cout << "---------------第" << this->m_Index << "轮晋级选手信息如下：-------------------" << endl;

	vector<int> v;
	if (this->m_Index == 1) {
		v = this->v2;
	}
	else {
		v = this->vVictory;
	}

	for (vector<int>::iterator i = v.begin(); i != v.end(); i++)
	{
		cout << "编号:" << *i << " 姓名:"<<this->m_Speaker[*i].m_Name<<" 成绩:"<<this->m_Speaker[*i].m_Score[this->m_Index-1]<<endl;
	}

	system("pause");

	return;
}

void speechManager::saveRecord()
{
	ofstream ofs;

	ofs.open("speech.csv", ios::out | ios::app);

	//将每个人数据写入到文件中
	for (vector<int>::iterator it = vVictory.begin(); it != vVictory.end(); it++)
	{
		ofs << *it << "," << m_Speaker[*it].m_Score[1] << ",";
	}
	ofs << endl;

	ofs.close();

	cout << "记录已保存" << endl;

	this->fileIsEmpty = false;

	this->loadRecord();
}

void speechManager::loadRecord()
{
	ifstream ifs;
	ifs.open("speech.csv", ios::in);

	if (!ifs.is_open())
	{
		this->fileIsEmpty = true;
		cout << "文件不存在!" << endl;
		ifs.close();

		return;
	}

	char ch;
	ifs >> ch;

	if (ifs.eof())
	{
		cout << "文件为空！" << endl;
		this->fileIsEmpty = true;
		ifs.close();
		return;
	}

	//文件存在，且不为空:
	this->fileIsEmpty = false;

	ifs.putback(ch);//把取出来的字符放回去

	string data;
	int index = 0;

	while (ifs >> data)
	{
		vector<string> v;

		int pos = -1;
		int start = 0;

		while (true)
		{
			pos = data.find(",", start);
			if (pos == -1)
			{
				//没有找到
				break;
			}

			string temp = data.substr(start, pos - start);
			
			v.push_back(temp);

			start = pos + 1;
		}
		
		this->m_Record.insert(make_pair(index, v));
		index++;
	}

	ifs.close();
}


void speechManager::showRecord()
{
	this->loadRecord();

	if (this->fileIsEmpty)
	{
		cout << "文件不存在，或记录为空！" << endl;
	}
	
	else for (int i = 0; i<this->m_Record.size(); i++)
	{
		cout << "第" << i + 1 << "届" <<
			"冠军编号:" << this->m_Record[i][0] << "得分：" << this->m_Record[i][1] << " "
			"亚军编号:" << this->m_Record[i][2] << "得分：" << this->m_Record[i][3] << " "
			"季军编号:" << this->m_Record[i][4] << "得分：" << this->m_Record[i][5] << endl;
	}


	system("pause");
	system("cls");
}

void speechManager::exitSystem()
{
	cout << "欢迎下次使用!" << endl;
	exit(0);
}