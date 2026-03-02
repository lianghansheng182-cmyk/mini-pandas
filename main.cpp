#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<algorithm>
#include<functional>
#include<numeric>
using namespace std;
struct SensorData
{
	int id;
	double temperature;
	double confidence;
};
//bool compareConfidence(SensorData d1, SensorData d2)
//{
//	return d1.confidence > d2.confidence;
//}
int main()
{
	vector<SensorData> vSen;
	//vector<string>vData;
	SensorData sd;
	ifstream ifs;
	string line;
	ifs.open("sensor_data.csv", ios::in);
	if (!ifs.is_open())
	{
		cout << "文件不存在" << endl;
		ifs.close();
		system("pause");
		return 0;
	}
	/*char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		cout << "文件为空" << endl;
		ifs.close();
		system("pause");
		system("cls");
		return 0;
	}
	ifs.putback(ch);
	string data;
	while (ifs >> data)
	{
		vData.push_back(data);
	}*/
	
	//cout << "行数" << vData.size() << endl;

	/*for (vector<string>::iterator it = vData.begin(); it != vData.end(); it++)
	{
		int pos1 = it->find(",");
		int pos2 = it->find(",", pos1 + 1);
		sd.id = stoi(it->substr(0, pos1));
		sd.temperature = stod(it->substr(pos1+1,pos2-pos1-1 ));
		sd.confidence = stod(it->substr(pos2+1));
		vSen.push_back(sd);
	}*/
	while(getline(ifs,line))
	{
		int pos1 = line.find(",");
		int pos2 = line.find(",", pos1 + 1);
		sd.id = stoi(line.substr(0, pos1));
		sd.temperature = stod(line.substr(pos1 + 1, pos2 - pos1 - 1));
		sd.confidence = stod(line.substr(pos2 + 1));
		vSen.push_back(sd);
	}
	vector<SensorData>vClean;
	for (int i=0;i<vSen.size();i++)
	{
		if (vSen[i].temperature >=0)
		{
			vClean.push_back(vSen[i]);
		}
	}
	vSen = vClean;
	
	
	sort(vSen.begin(), vSen.end(), [](SensorData d1, SensorData d2) {return d1.confidence > d2.confidence; });

	for (vector<SensorData>::iterator it = vSen.begin(); it != vSen.end(); it++)
	{
		cout << (*it).id<<"," << (*it).temperature <<"," << (*it).confidence << endl;
	}
	double sum = 0;
	double aver = 0;
	/*for (vector<SensorData>::iterator it = vSen.begin(); it != vSen.end(); it++)
	{
		sum += it->temperature;
	}*/
	sum = accumulate(vSen.begin(), vSen.end(), 0.0, [](double currentData, SensorData d) {return currentData + d.temperature; });
	aver = sum / vSen.size();
	cout << "数据清洗完毕，有效数据的平均温度为：" << aver<<endl;
	ofstream ofs;
	ofs.open("cleanData.csv", ios::out);
	for (vector<SensorData>::iterator it = vSen.begin(); it != vSen.end(); it++)
	{
		ofs << it->id << "," << it->confidence << "," << it->temperature << endl;
	}
	return 0;
}