

//头文件


#pragma once
#include"datestruct.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
//#ifndef CAIDANLAN
//#define CAIDANLAN
//#endif // !CAIDANLAN

int caidan();//输出菜单函数
struct linkCARD* opencard(struct linkCARD* head, struct linkCARD* new);//1开新卡
             int findcard(struct linkCARD* head);//2查询卡





             int delatecard(struct linkCARD* head);//8删除卡