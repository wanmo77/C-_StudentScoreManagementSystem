#include<iostream>
#include<string>
#include<fstream> 
#include<algorithm>
#include<cstdlib>
using namespace std;
// 学生结构体：存储学号、姓名、三科成绩、总分
struct Student{
	string id;             //学号 
	string name;           //姓名 
	int score[3];          //各科成绩 
	int total;             //总分 
}; 

//打印菜单
void printMenu(){
	cout<<"============= 学生成绩管理系统 ============="<<endl;
	cout<<"1.添加学生信息"<<endl;
	cout<<"2.删除学生"<<endl;
	cout<<"3.修改成绩"<<endl;
	cout<<"4.按总分/学号排序"<<endl;
	cout<<"5.查找学生"<<endl;
	cout<<"6.文件保存"<<endl;
	cout<<"7.文件读取"<<endl;
	cout<<"8.查看所有学生信息"<<endl;
	cout<<"9.退出系统"<<endl;
	cout<<"============================================="<<endl;
	cout<<"请输入操作序号："; 
} 

//添加学生信息 
void addStudent(Student stu[],int &count){
	cout<<"请输入学生学号: ";
	cin>>stu[count].id;
	cout<<"请输入学生姓名：";
	cin>>stu[count].name;
	cout<<"请输入学生各科成绩（三科）：";
	stu[count].total=0;
	for(int i=0;i<3;i++){
		cin>>stu[count].score[i];
		stu[count].total+=stu[count].score[i];
	}
	count++;
	cout<<"添加成功!"<<endl; 
}

//删除学生信息
void deleteStudent(Student stu[],int &count){
	string idx;
	cout<<"请输入要删除的学生学号："; 
	cin>>idx;
	int exist=-1;
	for(int i=0;i<count;i++){
		if(stu[i].id==idx){
			exist=i;
			break;
		}
	}
	if(exist==-1){
		cout<<"未查到学生信息！"<<endl;
		return;
	}
	else{
		for(int i=exist;i<count-1;i++){
			stu[i]=stu[i+1];
		}
	}
	count--;
	cout<<"学号为"<<idx<<"的学生已成功删除！"<<endl;
} 

//修改成绩
void changeScore(Student stu[],int count){
	string idx;
	cout<<"请输入需要修改成绩的学生学号：";
	cin>>idx;
	int k=-1;
	for(int i=0;i<count;i++){
		if(idx==stu[i].id){
			k=i;
			break;
		} 
	}
	if(k==-1){
		cout<<"未找到相关学生信息！"<<endl;
		return; 
	}
	else{
		cout<<"请输入修改后的成绩：";
		for(int i=0;i<3;i++){
			cin>>stu[k].score[i];
		} 
		stu[k].total=stu[k].score[0]+stu[k].score[1]+stu[k].score[2];
		cout<<"修改成功！"<<endl;
	}
} 

//按总分或者学号排序
void xSort(Student stu[],int count) {
	if(count==0){
		cout<<"暂无学生数据，无法排序！"<<endl;
		return;
	}
	int i;
	cout<<"请选择排序方式：按总分排序（1）  按学号排序（2）"<<endl;
	cin>>i;
	if(i==1){
		sort(stu,stu+count,[](Student a,Student b){
			return a.total>b.total;
		});
		cout<<"已按总分降序排序完成！"<<endl;
	}
	else if(i==2){
		sort(stu,stu+count,[](Student a,Student b){
			return a.id<b.id;
		});
		cout<<"已按学号升序排序完成！"<<endl;
	}
	else{
		cout<<"输入错误！请仔细查看选择后重新输入！"<<endl;
	}
}

//查找学生
void searchStudent(Student stu[],int count){
	cout<<"请输入要查找学生的学号：";
	string id;
	cin>>id;
	int s=0;            //判断是否查找到学生 
	for(int i=0;i<count;i++){
		if(stu[i].id==id){
			cout<<"学号："<<stu[i].id<<endl;
			cout<<"姓名："<<stu[i].name<<endl;
			cout<<"各科成绩："<<stu[i].score[0]<<" "<<stu[i].score[1]<<" "<<stu[i].score[2]<<endl;
			cout<<"总分："<<stu[i].total<<endl;
			s=1;
			break;
		}
	}
	if(!s){
		cout<<"未查找到相关学生信息！"<<endl; 
	}
} 

//保存学生信息到文件
void saveToFile(Student stu[],int count){
	ofstream out("Students.txt");
	if(!out){
		cout<<"文件打开失败！"<<endl;
		return;
	}
	//写入学生数量 
	out<<count<<endl;
	//写入每个学生信息
	for(int i=0;i<count;i++){
		out<<stu[i].id<<" "<<stu[i].name<<" "
		<<stu[i].score[0]<<' '<<stu[i].score[1]<<" "
		<<stu[i].score[2]<<" "<<stu[i].total<<endl;
	} 
	out.close();
	cout<<"数据已保存"<<endl; 
} 

//从文件读取学生信息
void loadFromFile(Student stu[],int &count){
	ifstream in("Students.txt");
	if(!in){
		cout<<"暂无历史数据！"<<endl;
		return;
	}
	//读入学生数量 
	in>>count;   
	//读入学生信息 
	for(int i=0;i<count;i++){
		in>>stu[i].id>>stu[i].name
		>>stu[i].score[0]>>stu[i].score[1]
		>>stu[i].score[2]>>stu[i].total;
	}
	in.close();
	cout<<"数据加载成功！"<<endl;
} 

//输出所有学生信息
void printAllStudent(Student stu[],int count){
	if(count==0){
		cout<<"暂无学生信息！"<<endl;
		return;
	}
	for(int i=0;i<count;i++){
		cout<<stu[i].id<<" "<<stu[i].name<<" "
		<<stu[i].score[0]<<' '<<stu[i].score[1]<<" "
		<<stu[i].score[2]<<" "<<stu[i].total<<endl;
	}
	cout<<"所有学生信息输出完毕！"<<endl;
}

int main(){
	int choice;
	Student stu[100];    //最多存100个学生的信息 
	int stuCount=0;     //记录已添加的学生数 
	
	while(true){
		printMenu();
		cin>>choice;
		// 先判断输入是否为数字
		if(cin.fail()){
            cin.clear(); // 清空错误状态
            cin.ignore(100, '\n'); // 忽略错误输入
            cout<<"输入错误！请输入1-9的数字！"<<endl;
            system("pause");
            system("cls");
            continue;
        }
        //判断输入数字是否为1~9 
		if(!(0<choice&&choice<=9)){
			cout<<"输入错误！请重新输入！"<<endl;
			continue;
		}
		switch(choice){
			case 1:
				addStudent(stu,stuCount);break;
			case 2:
				deleteStudent(stu,stuCount);break;
			case 3:
				changeScore(stu,stuCount);break;
			case 4:
				xSort(stu, stuCount);break;
			case 5:
				searchStudent(stu,stuCount);break;
			case 6:
				saveToFile(stu,stuCount);break;
			case 7:
				loadFromFile(stu,stuCount);break;
			case 8:
				printAllStudent(stu,stuCount);break;
			case 9:
				cout<<"退出系统，感谢使用！"<<endl;
				exit(0);
			default:
				cout<<"输入无效！"<<endl;
				break;
		}
		//暂停一下，方便看结果 
		system("pause");
		system("cls");  //清屏，Windows系统 
	} 
	
	return 0;
}
