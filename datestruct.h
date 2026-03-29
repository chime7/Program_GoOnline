

//数据结构


#pragma once
#define NM 10000
typedef struct modelCARD {
	char name[11];//卡号
	char mima[9];//密码
	float nowmoney;//现存金额

	float paidmoney;//累计消费金额

	int status;//状态0-未上机，1-上机中，2-已删除
	int count;//上机次数


};
typedef struct linkCARD {
	struct modelCARD z;
	struct linkCARD* next;
};