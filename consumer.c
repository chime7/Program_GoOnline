

//与用户交互的功能


#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include "datestruct.h"


//000000开屏输出菜单，选择错误就重复输出
int caidan() {
	int mulu = 9;
		printf("欢迎进入计费管理系统\n");
		printf("------- 菜单------- \n");
		printf("1.添加卡\n");
		printf("2.查询卡\n");
		printf("3.上机\n");
		printf("4.下机\n");
		printf("5.充值\n");
		printf("6.退费\n");
		printf("7.查询统计\n");
		printf("8.注销卡\n");
		printf("0.退出\n");
		for (;;) {//除非退出，否则重复输出
		printf("请选择菜单项编号（0~8）：\n");
		scanf("%d", &mulu);
		if (mulu == 0)return 9;
		if (mulu > 0 && mulu < 9)break;
		else printf("输入的菜单项错误！\n");//超出数据范围就进行错误反馈
	}
		switch (mulu) {//反馈选择
		case 1:printf("\n--------添加卡--------\n"); return 1;
		case 2:printf("\n--------查询卡--------\n"); return 2;
		case 3:printf("\n---------上机---------\n"); return 3;
		case 4:printf("\n---------下机---------\n"); return 4;
		case 5:printf("\n---------充值---------\n"); return 5;
		case 6:printf("\n---------退费---------\n"); return 6;
		case 7:printf("\n--------查询统计-------\n"); return 7;
		case 8:printf("\n--------注销卡--------\n"); return 8;
		}
}



//111111新增卡的实现
struct linkCARD* opencard(struct linkCARD* head, struct linkCARD* a) {
	for (;;) {//进行卡号的输入
		int q = 0;
		printf("请输入卡号（长度为1~10）：");
		char lishi[20];
		scanf("%19s", lishi);//临时存储卡号
		int len = strlen(lishi);
		if (len <= 0 || len >= 11) {//判断卡号是否超过限度
			printf("卡号超过限度，请重新输入\n");
			continue;
		}
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(lishi, t->z.name) == 0) {//判断卡号是否已被使用
				printf("卡号已被占用，请重新设置\n"); q = 1;
				break;
			}
			if (t->next == NULL)break;
		}
		if (q == 0) {
			strcpy(a->z.name, lishi);
			printf("卡号设置成功，请设置密码\n");
			break;
		}
	}
	for (;;) {//进行密码的输入
		printf("请输入密码（长度为1~8）【不可以为“我忘记了”】：");
		char linshi[20];
		scanf("%19s", linshi);//临时存储密码
		int leng = strlen(linshi);
		if (strcmp(linshi, "我忘记了") == 0) {//部分密码不合规定 
			printf("密码不符合规定，请重新输入\n"); continue; }
		if (leng > 0 && leng < 9) {//判断密码是否超过限度
			strcpy(a->z.mima, linshi);
			printf("密码设置成功\n");
			break;
		}
		printf("密码长度过长，请重新设置\n");//密码超出长度的提示
	}
	printf("请设置开卡金额：");
	scanf("%f", &(a->z.nowmoney));
	a->z.paidmoney = 0.0;//累计消费金额、卡状态、上机次数进行初始化
	a->z.status = 0;
	a->z.count = 0;
	printf("\n---添加卡的信息如下---\n");//输出添加卡的信息
	printf("|卡号       |密码     |网卡状态 |上机次数 |累计消费金额 |现存金额\n");
	printf("|%-10s |%-8s |%-8d |%-8d |%.2f         |%.2f\n", a->z.name, a->z.mima, a->z.status, a->z.count, a->z.paidmoney, a->z.nowmoney);
	printf("----------------------\n");
	a->next = head;
	return a;
}



//222222查询卡的实现
char* findcardPRO1() {//卡号查询的输入和判断是否超限度，由于多次调用，分出来编写
	char chaxun[20];
	int len = 0;
	for (;;) {
		printf("\n请输入要查询卡号：");
		scanf("%19s", chaxun);//临时存储卡号
		len = strlen(chaxun);
		if (len > 0 && len < 11) break;//判断卡号是否超过限度
		else printf("卡号超过长度限制，请重试\n");
	}
	return chaxun;
}
int Countfoundnum2 = 0;//共查询到多少匹配的卡
char* findcardPRO2(struct linkCARD* head){//进行模糊查询
	int o = 0;//防止在第一次输入进行查询时，直接转到，与要查询的前半部分相同但与输入完全匹配的卡中
	for (;;) {
		char chaxun[20];//将临时保存长度合适的待查询卡号
		char* lins = findcardPRO1();
		strcpy(chaxun, lins);
		int len = strlen(chaxun);
		Countfoundnum2 = 0;//保证每次循环搜索匹配的卡时，都从0开始计数
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun, t->z.name) == 0) {//完全匹配的处理
				if (o == 1) {//第二次完全匹配，说明这个就是要查询的
					Countfoundnum2 = 1;
					return chaxun;
				}
				if (o == 0) {//第一次完全匹配，提示用户
					printf("如果您要查询的为 %-10s 的网卡，请重复输入此卡号\n", t->z.name);
					Countfoundnum2++;
					o = 1;
				}
			}
		}
		for (struct linkCARD* t = head; t != NULL; t = t->next) {//查找所有卡，模糊查询
			int q = 0;
			for (int i = 0; i < len; i++) {//挨个匹配
				if (chaxun[i] != t->z.name[i]) {
					q = 1; break;
				}
			}
			if (q == 0 && strcmp(chaxun, t->z.name) != 0) {//前面的部分如果完全匹配，则视为可以查询的对象
				Countfoundnum2++; printf("可能查询的网卡是卡号为 %-10s 的网卡\n", t->z.name);
			}
			if (t->next == NULL)break;
		}
		if (Countfoundnum2 == 0) {
			printf("未查询到您所需要的卡，请重试\n");
		}
	}
}
int findcard(struct linkCARD* head) {//正式进行卡号的查询
	if (head == NULL) {
		printf("不存在可查询的卡，请添加卡后重试\n");
		printf("------------------------------\n");
		return 0;
	}
	for (;;) {
		char* lins = findcardPRO2(head);
		char chaxun[20];//将临时保存长度合适,在数据库中找到至少一个匹配对象的待查询卡号
		strcpy(chaxun, lins);
		int len = strlen(chaxun);//计算待查询部分的长度
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun, t->z.name) == 0) {
				for (;;) {//通过密码进行用户身份验证
					printf("\n正在查询卡号为 %s 的卡，请输入密码继续或输入“我忘记了”退出\n", t->z.name);
					printf("请输入密码进行查询:");
					char chaxunmm[20];
					scanf("%19s", chaxunmm);
					if (strcmp(chaxunmm, "我忘记了") == 0)return 0;//允许用户“忘记密码”而退出
					if (strcmp(chaxunmm, t->z.mima) == 0) {//输出查询卡的信息
						printf("\n---查询卡的信息如下---\n");
						printf("|卡号       |密码     |网卡状态 |上机次数 |累计消费金额 |现存金额\n");
						printf("|%-10s |%-8s |%-8d |%-8d |%.2f         |%.2f\n", t->z.name, t->z.mima, t->z.status, t->z.count, t->z.paidmoney, t->z.nowmoney);
						printf("----------------------\n");
						return 0;
					}
				}
			}
			if (t->next == NULL)break;
		}
	}
}



//333333上机的实现



//444444下机的实现



//555555充值的实现
char* chargecardPRO1() {//预处理，充值卡号的输入和判断是否超限度
	char chaxun5[20];
	int len = 0;
	for (;;) {
		printf("\n请输入要充值卡号：");
		scanf("%19s", chaxun5);//临时存储卡号
		len = strlen(chaxun5);
		if (len > 0 && len < 11) break;//判断卡号是否超过限度
		else printf("卡号超过长度限制，请重试\n");
	}
	return chaxun5;
}
int Countchargenum5 = 0;//共查询到多少匹配的卡
char* chargecardPRO2(struct linkCARD* head) {//进行模糊查询
	int o = 0;//防止在第一次输入进行查询时，直接转到，与要查询的前半部分相同但与输入完全匹配的卡中
	for (;;) {
		char chaxun5[20];//将临时保存长度合适的待充值卡号
		char* lins = chargecardPRO1();
		strcpy(chaxun5, lins);
		int len = strlen(chaxun5);
		Countchargenum5 = 0;
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun5, t->z.name) == 0) {//完全匹配的处理
				if (o == 1) {//第二次完全匹配，说明这个就是要充值的
					Countchargenum5 = 1;
					return chaxun5;
				}
				if (o == 0) {//第一次完全匹配，提示用户
					printf("如果您要充值的为 %-10s 的网卡，请重复输入此卡号\n", t->z.name);
					Countchargenum5++;
					o = 1;
				}
			}
		}
		for (struct linkCARD* t = head; t != NULL; t = t->next) {//查找所有卡，模糊查询
			int q = 0;
			for (int i = 0; i < len; i++) {
				if (chaxun5[i] != t->z.name[i]) {
					q = 1; break;
				}
			}
			if (q == 0 && strcmp(chaxun5, t->z.name) != 0) {//前面的部分如果完全匹配，则视为预备注销的对象
				Countchargenum5++; printf("可能充值的网卡是卡号为 %-10s 的网卡\n", t->z.name);
			}
			if (t->next == NULL)break;
		}
		if (Countchargenum5 == 0) {
			printf("未查询到您所需要的卡，请重试\n");
		}
	}
}
int chargecard(struct linkCARD* head) {//正式进行卡的充值
	if (head == NULL) {
		printf("不存在可充值的卡，请添加卡后重试\n");
		printf("------------------------------\n");
		return 0;
	}
	for (;;) {
		char* lins = chargecardPRO2(head);
		char chaxun5[20];//将临时保存长度合适,在数据库中找到至少一个匹配对象的可注销卡号
		strcpy(chaxun5, lins);
		int len = strlen(chaxun5);//计算输入部分的长度
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun5, t->z.name) == 0) {
				for (;;) {//输入要充值的金额
					printf("\n请输入要充值的金额：");
					char linshi5[20];
					scanf("%19s", linshi5);
					if (linshi5)return 0;//允许用户“忘记密码”而退出
					//if (strcmp(chaxunmm, t->z.mima) == 0) {//调整已确认要注销卡的信息
					//	t->z.status = 2;
					//	printf("已成功注销卡号为 %-10s 的卡\n", t->z.name);
					//	printf("----------------------\n");
					//	return 0;
					//}
					//else printf("密码错误，请重试\n");
				}
			}
			if (t->next == NULL)break;
		}
	}
}


//666666退费的实现



//777777查询统计的实现



//888888注销卡的实现
char* delatecardPRO1() {//预处理，卡号注销的输入和判断是否超限度
	char chaxun8[20];
	int len = 0;
	for (;;) {
		printf("\n请输入要注销卡号：");
		scanf("%19s", chaxun8);//临时存储卡号
		len = strlen(chaxun8);
		if (len > 0 && len < 11) break;//判断卡号是否超过限度
		else printf("卡号超过长度限制，请重试\n");
	}
	return chaxun8;
}
int Countfoundnum8 = 0;//共查询到多少匹配的卡
char* delatecardPRO2(struct linkCARD* head) {//进行模糊查询
	int o = 0;//防止在第一次输入进行查询时，直接转到，与要查询的前半部分相同但与输入完全匹配的卡中
	for (;;) {
		char chaxun8[20];//将临时保存长度合适的待删除卡号
		char* lins = delatecardPRO1();
		strcpy(chaxun8, lins);
		int len = strlen(chaxun8);
		Countfoundnum8 = 0;
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun8, t->z.name) == 0) {//完全匹配的处理
				if (o == 1) {//第二次完全匹配，说明这个就是要查询的
					Countfoundnum8 = 1;
					return chaxun8;
				}
				if (o == 0) {//第一次完全匹配，提示用户
					printf("如果您要注销的为 %-10s 的网卡，请重复输入此卡号\n", t->z.name);
					Countfoundnum8++;
					o = 1;
				}
			}
		}
		for (struct linkCARD* t = head; t != NULL; t = t->next) {//查找所有卡，模糊查询
			int q = 0;
			for (int i = 0; i < len; i++) {
				if (chaxun8[i] != t->z.name[i]) {
					q = 1; break;
				}
			}
			if (q == 0 && strcmp(chaxun8, t->z.name) != 0) {//前面的部分如果完全匹配，则视为预备注销的对象
				Countfoundnum8++; printf("可能注销的网卡是卡号为 %-10s 的网卡\n", t->z.name);
			}
			if (t->next == NULL)break;
		}
		if (Countfoundnum8 == 0) {
			printf("未查询到您所需要的卡，请重试\n");
		}
	}
}
int delatecard(struct linkCARD* head) {//正式进行卡号的删除
	if (head == NULL) {
		printf("不存在可注销的卡，请添加卡后重试\n");
		printf("------------------------------\n");
		return 0;
	}
	for (;;) {
		char* lins = delatecardPRO2(head);
		char chaxun8[20];//将临时保存长度合适,在数据库中找到至少一个匹配对象的可注销卡号
		strcpy(chaxun8, lins);
		int len = strlen(chaxun8);//计算输入部分的长度
		for (struct linkCARD* t = head; t != NULL; t = t->next) {
			if (strcmp(chaxun8, t->z.name) == 0) {
				for (;;) {//通过密码进行用户身份验证
					printf("\n正在注销卡号为 %s 的卡，请输入密码继续或输入“我忘记了”退出\n", t->z.name);
					printf("请输入密码进行注销:");
					char chaxunmm[20];
					scanf("%19s", chaxunmm);
					if (strcmp(chaxunmm, "我忘记了") == 0)return 0;//允许用户“忘记密码”而退出
					if (strcmp(chaxunmm, t->z.mima) == 0) {//调整已确认要注销卡的信息
						t->z.status = 2;
						printf("已成功注销卡号为 %-10s 的卡\n", t->z.name);
						printf("----------------------\n");
						return 0;
					}
					else printf("密码错误，请重试\n");
				}
			}
			if (t->next == NULL)break;
		}
	}
}
