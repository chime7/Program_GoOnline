

//main程序，进行流程控制


#define _CRT_SECURE_NO_WARNINGS
#include"head.h"
#include"datestruct.h"
int main() {
	struct linkCARD f;
	struct linkCARD* head=NULL;
	int op=9;
	do{
		op = caidan();//输出菜单
		if (op == 1) { //添加卡
			struct linkCARD* new = (struct linkCARD*)malloc(sizeof(struct linkCARD));
			if (new == NULL) { printf("内存分配错误"); return 0; }
			memset(new, 0, sizeof(struct linkCARD));
			head=opencard(head,new);
		}
		if (op == 2) {//查询卡
			findcard(head); 
		}
		if (op == 3) {//上机
			;
		}
		if (op == 4) {//下机
			;
		}
		if (op == 5) {//充值
			;
		}
		if (op == 6) {//退费
			;
		}
		if (op == 7) {//查询统计
			;
		}
		if (op == 8) {//注销卡
			delatecard(head);
		}
	} while (op!=9);
	printf("感谢使用，欢迎下次再来");
	return 0;
}