#include <stdio.h>
#include <string.h>

#define ADD           1                    // 菜单选项[录入信息]
#define MODIFY        2                    // 菜单选项[修改信息]
#define DELETE        3                    // 菜单选项[删除信息] 
#define LIST          4                    // 菜单选项[列出信息]
#define SEARCH        5                    // 菜单选项[查询信息]
#define QUIT          0                    // 菜单选项[退出系统] 
#define NUM_LEN      13                    // 人员id长度 : NUM_LEN - 1
#define NAME_LEN      9                    // 人员名字长度 : NAME_LEN - 1 
#define NEGATIVE     '0'                   // 阴性
#define POSITIVE     '1'                   // 阳性
#define YANGKANG     '2'                   // 阳康
#define MALE         '0'                   // 男性 
#define FEMALE       '1'                   // 女性
#define TRUE          1                    // 逻辑值“真 ” 
#define FALSE         0                    // 逻辑值“假 ”
#define NOT_FOUND     -1                   // 搜索结果[找不到] 
#define DELETED       "deleted"            // “已删除 ”标记 
#define STU_FILE_1    "information.dat"    // 数据文件 1
#define STU_FILE_2    "people_blox.dat"    // 数据文件 2 

typedef int Bool;                          // 逻辑类型 

typedef struct time
{
	int year;                              // 年 
	int month;                             // 月 
	int day;                               // 日 
}Time;


typedef struct people_blox                 // 人员体温血氧检测记录结构体 
{
	char num_2[NUM_LEN];                   // 人员id 
	Time test;                             // 时间 
	double tem;                            // 体温(单位：摄氏度) 
	int blood_oxygen;                      // 血氧值 
}People_blox; 

typedef struct information                 // 人员的基本信息结构体 
{
	char num_1[NUM_LEN];                   // 人员id 
	char name[NAME_LEN];                   // 人员姓名 
	char gender;                           // 性别["0" :男(Male), "1" :女(Female)]
	char condition;                        // 现在状况["0" : 阴(NEGATIVE) ; "1" : 阳(POSITIVE) ; "2" : 阳康(YANGKANG)] 
}Information;

void loading();
void show_menu();
void add();
void modify();
void delete();
void list();
void search();
void input_information(Information * infor);
Bool write_information(Information infor);
void print_information(Information infor);
void edit_information(Information * infor);
Bool modify_information(Information infor, int index);
void input_people_blox(People_blox * blox);
Bool write_people_blox(People_blox blox);
void print_people_blox(People_blox blox);
void edit_people_blox(People_blox * blox);
Bool modify_people_blox(People_blox blox, int index);
void print_header_1();
void print_header_2();
int get_choice();
int input_string(char * string, int n);
int list_information();
int list_people_blox();

int main()
{
	int choice;
	while( (choice = get_choice()) != QUIT ){
		switch(choice){
			case ADD:
				add();
				break;
			case MODIFY:
				modify();
				break;
			case DELETE:
				delete();
				break;
			case LIST:
				list();
				break;
			case SEARCH:
				search();
				break;
			default:
				printf("非法输入，请重新选择\n");
		}
	}
	printf("已退出程序。\n");
	
	return 0;
}

int get_choice()
{
	int select;
	show_menu();
	scanf("%d", &select);
	return select;
}

void show_menu()                        //主菜单 
{
	printf("\n\t\t\t           功能菜单\n");
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t%d. 录入信息\n", ADD);
	printf("\t\t\t\t%d. 修改信息\n", MODIFY);
	printf("\t\t\t\t%d. 删除信息\n",DELETE);
	printf("\t\t\t\t%d. 列出信息\n", LIST);
	printf("\t\t\t\t%d. 查询信息\n", SEARCH);
	printf("\t\t\t\t%d. 退出系统\n", QUIT);
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择: ");
}

void show_menu_1()                      //录入信息菜单 
{
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t请选择你要录入的内容：\n"); 
	printf("\t\t\t\t1.人员的基本信息\n");
	printf("\t\t\t\t2.人员的体温血氧检测记录\n");
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择：");
}

void show_menu_2()                      //删除信息菜单 
{
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t请选择你要删除的内容：\n"); 
	printf("\t\t\t\t1.删除某个人员的基本信息\n");
	printf("\t\t\t\t2.删除所有人员的基本信息\n");
	printf("\t\t\t\t3.删除某个人员的体温血氧检测记录\n");
	printf("\t\t\t\t4.删除所有人员的体温血氧检测记录\n"); 
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择：");
}

void show_menu_3()                      //列出信息菜单 
{
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t请选择你要查看的内容：\n"); 
	printf("\t\t\t\t1.所有的人员的基本信息\n");
	printf("\t\t\t\t2.所有的体温血氧检测记录\n");
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择：");
}

void show_menu_4()                      //修改信息菜单 
{
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t请选择你要修改的内容：\n"); 
	printf("\t\t\t\t1.某个人员的基本信息\n");
	printf("\t\t\t\t2.某个人员的体温血氧检测记录\n");
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择：");
}

void show_menu_5()                      //查看信息菜单 
{
	printf("\t\t\t========================================\n");
	printf("\t\t\t\t请选择你要查找的内容：\n"); 
	printf("\t\t\t\t1.某个人员的所有基本信息\n"); 
	printf("\t\t\t\t2.某个人员的所有体温血氧检测记录\n");
	printf("\t\t\t\t3.某个人员的最高体温\n");
	printf("\t\t\t\t4.某个人员的最高血氧值和最低血氧值\n"); 
	printf("\t\t\t========================================\n");
	printf("\t\t\t>>>请选择：");
}
 
void add()                              //录入信息 
{
	Information infor;
	People_blox blox;
	int letter;
	show_menu_1();
	scanf("%d",&letter);
	if (letter == 1){
		printf(">>>请输入该人员信息：\n");
		input_information(&infor);
		if (write_information(infor)){
			printf("\n>>>已录入该人员的信息 : \n");
			print_header_1();
			print_information(infor);
		}
		else{
			printf("\n>>>保存该人员的信息失败！\n");
		} 
	}
	else if (letter == 2){
		printf(">>>请输入人员的体温血氧检测记录：\n"); 
		input_people_blox(&blox);
		if (write_people_blox(blox)){
			printf("\n>>>已录入体该人员的体温血氧检测记录 ：\n");
			print_header_2();
			print_people_blox(blox);
		}
		else{
			printf("\n>>>保存该人员的体温血氧检测记录失败！\n");
		}
	}
 }

void modify()                        //修改信息 
{
	Information infor;
	People_blox blox;
	int index;
	int letter;
	char num_1[NUM_LEN];
	char num_2[NUM_LEN];
	show_menu_4();
	scanf("%d",&letter);
	if (letter == 1){
		printf(">>>请输入待修改人员的id[%d字符]：", NUM_LEN - 1);
	    input_string(num_1, NUM_LEN);
	    index = search_by_num_1(&infor, num_1);
	    if(index == NOT_FOUND){
		    printf("\n>>>没有此id：%s。\n", num_1);
	    }
		else{
		    edit_information(&infor);
		    if(modify_information(infor, index)){
			    printf("\n>>>已修改的人员的基本信息为：\n");
			    print_header_1();
			    print_information(infor);
		    }
		    else{
			    printf("\n>>>保存人员的基本信息失败！\n");
		    }
	    }
    }
	else if (letter == 2){
		printf(">>>请输入待修改人员的id[%d字符]：", NUM_LEN - 1);
	    input_string(num_2, NUM_LEN);
	    index = search_by_num_2(&blox, num_2);
	    if(index == NOT_FOUND){
		    printf("\n>>>没有此id：%s。\n", num_2);
	    }
		else{
		    edit_people_blox(&blox);
		    if(modify_people_blox(blox, index)){
			    printf("\n>>>已修改的人员的体温血氧检测记录为：\n");
			    print_header_2();
			    print_people_blox(blox);
		    }
		    else{
			    printf("\n>>>保存人员的体温血氧检测记录失败！\n");
		    }
	    }
	}
}
 
void delete()                        //删除信息 
{
	Information infor;
	People_blox blox;
	int index;
	int letter;
	char num_1[NUM_LEN];
	char num_2[NUM_LEN];
	show_menu_2();
	scanf("%d",&letter);
	if (letter == 1){
		printf(">>>请输入待删除人员id[%d字符]：", NUM_LEN - 1);
	    input_string(num_1, NUM_LEN);
	    index = search_by_num_1(&infor, num_1);
	    if(index == NOT_FOUND){
		    printf("\n>>>没有此id：%s。\n", num_1);
	    }
		else{
		    strcpy(infor.num_1, DELETED);
		    if(modify_information(infor, index)){
			    printf("\n>>>已删除id为%s的人员的基本信息。\n", num_1);
		    }
		    else{
			printf("\n>>>删除该人员的信息失败！\n");
		    }
	    }	
	}
	else if (letter == 2){
		FILE * fp_1 = fopen(STU_FILE_1, "w+");
		if(fp_1 == NULL){
		    printf("\n>>>删除所有人员的基本信息失败！\n"); 
	    }
	    else{
	    	printf("\n>>>删除所有人员的基本信息成功！\n");
		}
	    fclose(fp_1);
	}
	else if (letter == 3){
		printf(">>>请输入待删除人员id[%d字符]：", NUM_LEN - 1);
	    input_string(num_2, NUM_LEN);
	    index = search_by_num_2(&blox, num_2);
	    if(index == NOT_FOUND){
		    printf("\n>>>没有此id：%s。\n", num_2);
	    }
		else{
		    strcpy(blox.num_2, DELETED);
		    if(modify_people_blox(blox, index)){
			    printf("\n>>>已删除id为%s的人员的体温血氧检测记录。\n", num_2);
		    }
			else{
			    printf("\n>>>删除该人员的体温血氧检测记录失败！\n");
		    }
	    }	
	}
	else if (letter == 4){
		FILE * fp_2 = fopen(STU_FILE_2, "w+");
		if(fp_2 == NULL){
		    printf("\n>>>删除所有人员的体温血氧检测记录失败！\n"); 
	    }
	    else{
	    	printf("\n>>>删除所有人员的体温血氧检测记录成功！\n");
		}
	    fclose(fp_2);
	}
}
 
void list()                  //列出信息 
{
	int count;
	int letter;
	show_menu_3();
	scanf("%d",&letter);
	if (letter == 1){
		print_header_1();
	    if((count = list_information()) > 0){
		    printf("\n>>>一共有%d个人员的基本信息。\n", count);
	    }
	    else{
		printf("\n>>>目前没有人员的基本信息。\n");
 	    }	
	}
	else if (letter == 2){
		print_header_2();
	    if((count = list_people_blox()) > 0){
		    printf("\n>>>一共有%d个人员的体温血氧检测记录。\n", count);
	    }
	    else{
		printf("\n>>>目前没有人员的体温血氧检测记录。\n");
	    }	
	}
}

void search()                      //寻找信息 
{
	Information infor;
	People_blox blox;
	int index;
	int letter;
	int count; 
	char NUM_1[NUM_LEN];
	char NUM_2[NUM_LEN];
	show_menu_5();
	scanf("%d",&letter);
	if (letter == 1){
		printf(">>>请输入待查找人员的id[%d字符] ：", NUM_LEN - 1);
	    input_string(NUM_1, NUM_LEN);
	    index = search_by_num_1(&infor, NUM_1);
	    if(index == NOT_FOUND){
		    printf("\n>>>没有此id的基本信息：%s。\n", NUM_1);
	    }
	    else{
		    printf("\n>>>查找结果：\n");
		    print_header_1();
		    print_information(infor);
	    }
	}
	else if (letter == 2){
		printf(">>>能力不足，开发不出来TVT");
	}
	else if (letter == 3){
		printf(">>>能力不足，开发不出来TVT");
	}
	else if (letter == 4){
		printf(">>>能力不足，开发不出来TVT");
	} 
}

int list_information()
{
	Information infor;
	int count = 0;
	FILE * fp_1 = fopen(STU_FILE_1, "rb");
	if(fp_1 == NULL){
		return count; 
	}
	while(1){
		fread(&infor, sizeof(Information), 1, fp_1);
		if(feof(fp_1)){
			break;
		}
		if( strcmp(infor.num_1, DELETED) != 0){
			print_information(infor);
			printf("\n");
			count++;
		}	
	}
	fclose(fp_1);
	return count;
}

int list_people_blox()
{
	People_blox blox;
	int count = 0;
	FILE * fp_2 = fopen(STU_FILE_2, "rb");
	if(fp_2 == NULL){
		return count; 
	}
	while(1){
		fread(&blox, sizeof(People_blox), 1, fp_2);
		if(feof(fp_2)){
			break;
		}
		if( strcmp(blox.num_2, DELETED) != 0){
			print_people_blox(blox);
			printf("\n");
			count++;
		}	
	}
	fclose(fp_2);
	return count;
}

int search_by_num_1(Information * infor, char * num)
{
	int index = 0;
	FILE * fp_1 = fopen(STU_FILE_1, "rb");
	if(fp_1 == NULL){
		return NOT_FOUND;
	}
	while(1){
		fread(infor, sizeof(Information), 1, fp_1);
		if(feof(fp_1)){
			break;
		}
		if((strcmp(infor->num_1, DELETED) != 0)&&(strcmp(infor->num_1, num) == 0)){
			fclose(fp_1);
			return index;
		}
		index++;
	}
	fclose(fp_1);
	return NOT_FOUND;
}

int search_by_num_2(People_blox * blox, char * num)
{
	int index = 0;
	FILE * fp_2 = fopen(STU_FILE_2, "rb");
	if(fp_2 == NULL){
		return NOT_FOUND;
	}
	while(1){
		fread(blox, sizeof(People_blox), 1, fp_2);
		if(feof(fp_2)){
			break;
		}
		if((strcmp(blox->num_2, DELETED) != 0)&&(strcmp(blox->num_2, num) == 0)){
			fclose(fp_2);
			return index;
		}
		index++;
	}
	fclose(fp_2);
	return NOT_FOUND;
}
 
void input_information(Information * infor)
{
    printf("\n>>>请输入该人员的id[%d字符] ：",NUM_LEN - 1); 
  	input_string(infor->num_1,NUM_LEN);
  	printf(">>>请输入该人员的名字[%d字符] ：",NAME_LEN - 1);
  	input_string(infor->name,NAME_LEN);
  	printf(">>>请输入该人员的性别[%c:男，%c:女] ：", MALE, FEMALE);
	scanf(" %c", &infor->gender);
  	printf(">>>请输入人员的现在状况[%c : 阴性 , %c : 阳性 , %c : 阳康] ：",NEGATIVE,POSITIVE,YANGKANG);
  	scanf(" %c",&infor->condition);   // %c的左边有一个空格，抵消上一个回车符
}
  
void input_people_blox(People_blox * blox) 
{
	printf("\n>>>请输入人员的id[%d字符] ；",NUM_LEN - 1);
	input_string(blox->num_2,NUM_LEN);
	printf(">>>请输入检测时间[年-月-日] ：");
	scanf("%d-%d-%d",&blox->test.year,&blox->test.month,&blox->test.day); 
	printf(">>>请输入体温(单位：摄氏度) ：");
	scanf("%lf",&blox->tem);
	printf(">>>请输入血氧值(0-100) ：");
	scanf("%d",&blox->blood_oxygen); 
} 

Bool write_information(Information infor)
{
	int count;
	FILE * fp_1 = fopen(STU_FILE_1, "ab");
	if(fp_1 == NULL){
		return FALSE; 
	}
	count = fwrite(&infor, sizeof(Information), 1, fp_1); 
	fclose(fp_1);
	if(count == 1){
		return TRUE; 
	}
	else{
		return FALSE;
	}	
}

Bool write_people_blox(People_blox blox)
{
	int count;
	FILE * fp_2 = fopen(STU_FILE_2, "ab");
	if(fp_2 == NULL){
		return FALSE; 
	}
	count = fwrite(&blox, sizeof(People_blox), 1, fp_2); 
	fclose(fp_2);
	if(count == 1){
		return TRUE; 
	}
	else{
		return FALSE;
	}	
}

Bool modify_information(Information infor, int index)
{
	int count;
	FILE * fp_1 = fopen(STU_FILE_1, "rb+");
	if(fp_1 == NULL){
		return FALSE; 
	}
	fseek(fp_1, sizeof(Information) * index, SEEK_SET);
	count = fwrite(&infor, sizeof(Information), 1, fp_1); 
	fclose(fp_1);
	if(count == 1){
		return TRUE; 
	}
	else{
		return FALSE;
	}	
}

Bool modify_people_blox(People_blox blox, int index)
{
	int count;
	FILE * fp_2 = fopen(STU_FILE_2, "rb+");
	if(fp_2 == NULL){
		return FALSE; 
	}
	fseek(fp_2, sizeof(People_blox) * index, SEEK_SET);
	count = fwrite(&blox, sizeof(People_blox), 1, fp_2); 
	fclose(fp_2);
	if(count == 1){
		return TRUE; 
	}
	else{
		return FALSE;
	}	
}

void edit_information(Information * infor)
{
	printf("\n>>>姓名[%d字符] ：%s\n", NAME_LEN - 1, infor->name);
	printf(">>>姓名[%d字符] ：", NAME_LEN - 1);
	input_string(infor->name, NAME_LEN);
	printf(">>>性别 ：%s\n", infor->gender == MALE ? "男" : "女");
	printf(">>>性别[%c:男，%c:女] ：", MALE, FEMALE);
	scanf(" %c", &infor->gender);
	scanf("%c",&infor->condition);
	if (infor->condition = NEGATIVE){
		printf(">>>现在状况 ：%s\n",infor->condition == NEGATIVE ? "阴性" : "阳性");
	    printf(">>>现在状况[%c : 阴性 , %c : 阳性 , %c : 阳康] ：",NEGATIVE,POSITIVE,YANGKANG);
	    scanf(" %c",&infor->condition);
	}
	else if (infor->condition = POSITIVE){
		printf(">>>现在状况 ：%s\n",infor->condition == POSITIVE ? "阴性" : "阳性");
	    printf(">>>现在状况[%c : 阴性 , %c : 阳性 , %c : 阳康] ：",NEGATIVE,POSITIVE,YANGKANG);
	    scanf(" %c",&infor->condition);
	}
	else if (infor->condition = YANGKANG){
		printf(">>>现在状况 ：%s\n",infor->condition == YANGKANG ? "阳康" : "阴性");
	    printf(">>>现在状况[%c : 阴性 , %c : 阳性 , %c : 阳康] ：",NEGATIVE,POSITIVE,YANGKANG);
	    scanf(" %c",&infor->condition);
	}
}

void edit_people_blox(People_blox * blox)
{
	printf(">>>体温(单位：摄氏度) ：%.1lf\n", blox->tem);
	printf(">>>体温(单位：摄氏度) ：");
	scanf("%lf",&blox->tem);
	printf(">>>血氧值(0-100) ：%d\n", blox->blood_oxygen);
	printf(">>>血氧值(0-100) ：");
	scanf("%d",&blox->blood_oxygen);
	printf("检测时间[年-月-日] ：");
	printf("%d-%d-%d\n", blox->test.year, blox->test.month, blox->test.day);
	printf("检测时间[年-月-日] ：");
	scanf("%d-%d-%d", &blox->test.year, &blox->test.month, &blox->test.day);
}

void print_header_1()
{
	int i;
	printf("\n%10s%13s%10s%15s", "人员id", "姓名","性别","现在状况");
	for(i = 0;i < 55;i ++){
		printf("%c",'-');
	}
	printf("\n");	 
}

void print_header_2()
{
	int i;
	printf("\n%10s%13s%14s", "人员id", "体温", "血氧值");
	printf("%20s", "检测时间");
	for(i = 0;i < 55;i ++){
		printf("%c",'-');
	}
	printf("\n");	 
}

void print_information(Information infor)
{
	printf("%9s%13s", infor.num_1, infor.name);
	printf("%10s", infor.gender == MALE ? "男" : "女");
	if (infor.condition != YANGKANG){
	    printf("%14s", infor.condition == NEGATIVE ? "阴性" : "阳性");
	}
	else {
		printf("%14s", infor.condition == YANGKANG ?"阳康" : "阴性");
	}
}

void print_people_blox(People_blox blox)
{
	printf("%9s%14.1lf%12d", blox.num_2, blox.tem, blox.blood_oxygen);
	printf("%17d-%02d-%02d", blox.test.year, blox.test.month, blox.test.day);
}
  
int input_string(char * string, int n)
{
	char format[80];
	sprintf(format,"%%%ds", n - 1);
	return scanf(format, string);
}
