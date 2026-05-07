#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<Windows.h>

#define Max_Customers 3
#define Max_Rollcake 3
#define Max_Onplate 3
#define Max_Stock 10
#define Time_Per_Day 120
#define Patience_Time 30

//卷饼
typedef struct {
	int Rollcake_Doughcake;
	int Rollcake_HasMeat;
	int Rollcake_HasCucumber;
	int Rollcake_HasSause;
	int Rollcake_HasFries;
	int Rollcake_HasKetchup;
	int Rollcake_Rolled;
	int Rollcake_Packaged;
}Rollcake;

//薯条、可乐
typedef struct {
	int Fries_HasBox;
	int Fries_Filled;
}Fries;

typedef struct {
	int Cola_HasBottle;
	int Cola_Filled;
}Cola;

//顾客
typedef struct {
	int Want_Rollcake;
	int Want_Fries;
	int Want_Cola;
	int Rollcake_Meat;
	int Rollcake_Cucumber;
	int Rollcake_Sause;
	int Rollcake_Fries;
	int Rollcake_Ketchup;

	int Patience;
	int Received_Rollcake;
	int Received_Fries;
	int Received_Cola;

	int Satisfied;
}Customer;

//库存
typedef struct {
	int doughcake;
	int meat;
	int cucumber;
	int sauce;
	int fries_incake;
	int ketchup;
	int cola;
	int fries;
	int cake_package;
	int fries_box;
	int cola_bottle;
}Inventory;

//店铺升级
typedef struct {
	int hasAutomeat;
	int hasGoldenPlate;
	int capacity;
	int upgrade_cost;
}ShopUpgrades;

//游戏状态
typedef struct {
	int Game_Mainmenu;
	int Game_Shop;
	int Game_Entrance;
	int day;
	int total_coins;
	int daily_coins;
	int remaining_time;

	Inventory inventory;
	Rollcake current_Rollcake;
	Fries current_Fries;
	Cola current_Cola;

	Customer customers[Max_Customers];
	int count_customers;

	ShopUpgrades upgrades;

	int Rollcake_price;
	int Fries_price;
	int Cola_price;
}Game;

//清屏
void clearScreen()
{
	system("cls");
}

//随机数
int getRandom(int min, int max)
{
	return rand() % (max - min + 1) + min;
}


//初始化库存
void init_Inventory(Inventory* inv)
{
	inv->doughcake = 0;
	inv->meat = 0;
	inv->cucumber = 0;
	inv->sauce = 0;
	inv->fries_incake = 0;
	inv->ketchup = 0;
	inv->cola = 0;
	inv->fries = 0;
	inv->cake_package = 10;
	inv->fries_box = 10;
	inv->cola_bottle = 10;
}

//初始化食品
void init_Rollcake(Rollcake* rollcake)
{
	rollcake->Rollcake_Doughcake = 0;
	rollcake->Rollcake_HasCucumber = 0;
	rollcake->Rollcake_HasFries = 0;
	rollcake->Rollcake_HasKetchup = 0;
	rollcake->Rollcake_HasMeat = 0;
	rollcake->Rollcake_HasSause = 0;
	rollcake->Rollcake_Packaged = 0;
	rollcake->Rollcake_Rolled = 0;
}

void init_Cola(Cola* cola)
{
	cola->Cola_HasBottle = 0;
	cola->Cola_Filled = 0;
}

void init_Fries(Fries* fries)
{
	fries->Fries_HasBox = 0;
	fries->Fries_Filled = 0;
}

//初始化升级
void init_Upgrades(ShopUpgrades* upgrades)
{
	upgrades->hasAutomeat = 0;
	upgrades->hasGoldenPlate = 0;
	upgrades->capacity = 1;
}


//生成顾客需求
void init_Customer(Customer* customer) {
	customer->Satisfied = 0;
	customer->Received_Cola = 0;
	customer->Received_Fries = 0;
	customer->Received_Rollcake = 0;
	customer->Want_Rollcake = getRandom(0, 1);
	customer->Want_Fries = getRandom(0, 1);
	customer->Want_Cola = getRandom(0, 1);
	if (!customer->Want_Rollcake && !customer->Want_Fries && !customer->Want_Cola) 
	{
		customer->Want_Rollcake = 1;
	}

	if (customer->Want_Rollcake)
	{
		customer->Rollcake_Meat = getRandom(0, 1);
		customer->Rollcake_Cucumber = getRandom(0, 1);
		customer->Rollcake_Sause = getRandom(0, 1);
		customer->Rollcake_Fries = getRandom(0, 1);
		customer->Rollcake_Ketchup = getRandom(0, 1);

		if (!customer->Rollcake_Meat && !customer->Rollcake_Cucumber && !customer->Rollcake_Sause && !customer->Rollcake_Fries && !customer->Rollcake_Ketchup)
		{
			customer->Rollcake_Meat = 1;
		}
	}

	else {
		customer->Want_Cola = 1;
		customer->Rollcake_Fries = 1;
	}
	customer->Patience = Patience_Time;
}

int is_satisfied(Customer* customer)
{
	if ((customer->Want_Cola == customer->Received_Cola) && (customer->Want_Fries == customer->Received_Fries) && (customer->Want_Rollcake == customer->Received_Rollcake))
		return 1;
	return 0;
}

void print_Customer(Game* game)
{
	for (int i = 0; i < game->count_customers; ++i)
	{
		printf("顾客订单%d: (耐心：%ds) \n", i+1, game->customers[i].Patience);
		printf("-卷饼需求：");
		if (game->customers[i].Want_Rollcake == 0)
			printf("无\n");
		else 
		{
			if (game->customers[i].Rollcake_Meat == 1)
				printf("肉 ");
			if (game->customers[i].Rollcake_Cucumber == 1)
				printf("黄瓜 ");
			if (game->customers[i].Rollcake_Sause == 1)
				printf("沙司 ");
			if (game->customers[i].Rollcake_Fries==1)
				printf("夹薯条 ");
			if (game->customers[i].Rollcake_Ketchup == 1)
				printf("番茄酱 ");
			if (game->customers[i].Received_Rollcake==1)
				printf("（已收到） ");
			printf("\n");
		}

		printf("-小吃：");
		if (!game->customers[i].Want_Cola && !game->customers[i].Want_Fries)
			printf("无\n");
		else
		{
			if (game->customers[i].Want_Cola == 1) {
				printf("可乐 ");
				if (game->customers[i].Received_Cola == 1)
					printf("(已收到) ");
				printf(" | ");
			}
			if (game->customers[i].Want_Fries==1) {
				printf("薯条 ");
				if (game->customers[i].Received_Fries == 1)
					printf("(已收到) ");
				printf(" | ");
			}
			printf("\n");
		}
		printf("\n");
	}
}


//升级部分
void print_Shop(Game* game)
{
	printf("可选升级\n\n");
	printf("1.自动切肉机                            50金币");
	if (game->upgrades.hasAutomeat == 1)
		printf("(已拥有)");
	printf("\n");
	printf("2.金盘子(增加卷饼价值)                  100金币");
	if (game->upgrades.hasGoldenPlate == 1)
		printf("(已拥有)");
	printf("\n");
	printf("3.扩充店面(当前可容纳顾客数：%d)         100金币", game->upgrades.capacity);
	printf("\n");
	printf("0.退出商店\n");
	return;
}

void show_Shop(Game* game)
{
	while (game->Game_Shop == 1)
	{
		clearScreen();
		print_Shop(game);
		getchar();
		printf("请输入选择：");
		int choice;
		scanf_s("%d", &choice);
		switch (choice)
		{
		case 0:
			game->Game_Shop = 0;
			game->Game_Entrance = 1;
			break;
		case 1:
			if (game->upgrades.hasAutomeat == 1)
			{
				printf("已拥有！\n");
				Sleep(1000);
				break;
			}
			if (game->total_coins >= 50)
			{
				printf("购买成功！\n");
				Sleep(1000);
				game->upgrades.hasAutomeat = 1;
				game->total_coins -= 50;
			}
			else {
				printf("金币不足！\n");
				Sleep(1000);
			}
			break;

		case 2:
			if (game->upgrades.hasGoldenPlate == 1)
			{
				printf("已拥有\n");
				Sleep(1000);
				break;
			}
			if (game->total_coins >= 100)
			{
				printf("购买成功！\n");
				Sleep(1000);
				game->upgrades.hasGoldenPlate = 1;
				game->total_coins -= 100;
			}
			else
			{
				printf("金币不足！\n");
				Sleep(1000);
			}
			break;

		case 3:
			if (game->upgrades.capacity == Max_Customers)
			{
				printf("已扩建至最大！\n");
				Sleep(1000);
				break;
			}
			if (game->total_coins >= 100)
			{
				printf("扩建成功！\n");
				Sleep(1000);
				game->upgrades.capacity += 1;
				game->total_coins -= 100;
				game->count_customers = game->upgrades.capacity;
			}
			else
			{
				printf("金币不足！\n");
				Sleep(1000);
			}
			break;
		}
	}
}


//主界面打印
void print_table(Game* game)
{
	printf("【卷饼台】");
	if (game->current_Rollcake.Rollcake_Doughcake == 0)
		printf(" 空 |");
	else
		printf(" 制作中 | ");

	printf(" 配料:[");
	if (game->current_Rollcake.Rollcake_HasMeat == 1)
		printf(" 肉 ");
	if (game->current_Rollcake.Rollcake_HasCucumber == 1)
		printf(" 黄瓜 ");
	if (game->current_Rollcake.Rollcake_HasSause == 1)
		printf(" 沙司 ");
	if (game->current_Rollcake.Rollcake_HasFries)
		printf(" 夹薯条 ");
	if (game->current_Rollcake.Rollcake_HasKetchup == 1)
		printf(" 番茄酱 ");
	printf("] |");

	if (game->current_Rollcake.Rollcake_Rolled == 0)
		printf(" 未卷 |");
	else
		printf(" 已卷起 |");

	if (game->current_Rollcake.Rollcake_Packaged == 0)
		printf(" 未包 ");
	else
		printf(" 已包装 ");

	printf("\n");
	return;
}

void print_snack(Game* game)
{
	printf("【小吃台】");

	printf(" 薯条：");
	if (game->current_Fries.Fries_HasBox == 0)
		printf("无 |");
	else
		printf("制作中 |");

	printf(" 可乐：");
	if (game->current_Cola.Cola_HasBottle == 0)
		printf("无 |");
	else
		printf("制作中 |");

	printf("\n");
}

void print_upgrades(Game* game)
{
	if (game->upgrades.hasAutomeat == 0 and game->upgrades.hasGoldenPlate == 0) {
		printf("无");
	}
	else {
		if (game->upgrades.hasAutomeat == 1)
			printf("自动切肉机    ");
		if (game->upgrades.hasGoldenPlate)
			printf("金盘子(卷饼价值增加)    ");
	}
	printf("\n");
	return;
}


//辅助交货函数
void give_rollcake_to(Game* game)
{
	if (!game->current_Rollcake.Rollcake_Packaged) {
		printf("请先制作好卷饼！");
		Sleep(1000);
		return;
	}

	getchar();
	int choice;
	printf("请选择要服务的顾客：\n");
	scanf_s("%d", &choice);
	if (choice > game->count_customers || choice < 1)
	{
		printf("选择正确的订单！\n");
		Sleep(1000);
		return;
	}
	
	if (game->customers[choice - 1].Want_Rollcake == 0)
	{
		init_Rollcake(&game->current_Rollcake);
		printf("制作错误！未能获得金币\n");
		Sleep(1000);
		return;
	}
	
	if(!(game->customers[choice-1].Rollcake_Cucumber==game->current_Rollcake.Rollcake_HasCucumber 
		&& game->customers[choice - 1].Rollcake_Fries==game->current_Rollcake.Rollcake_HasFries 
		&& game->customers[choice - 1].Rollcake_Ketchup==game->current_Rollcake.Rollcake_HasKetchup 
		&& game->customers[choice - 1].Rollcake_Meat==game->current_Rollcake.Rollcake_HasMeat
		&& game->customers[choice - 1].Rollcake_Sause==game->current_Rollcake.Rollcake_HasSause))
	{
		game->customers[choice - 1].Received_Rollcake = 1;
		init_Rollcake(&game->current_Rollcake);
		printf("制作错误！未能获得金币\n");
		Sleep(1000);
		return;
	}

	if (game->customers[choice - 1].Received_Rollcake == 0) {
		game->daily_coins += game->Rollcake_price;
		printf("服务成功！获得%d金币\n", game->Rollcake_price);
	}
	game->customers[choice - 1].Received_Rollcake = 1;
	init_Rollcake(&game->current_Rollcake);
	Sleep(1000);
	return;
}

void give_fries_to(Game* game)
{
	if (!game->current_Fries.Fries_Filled) {
		printf("请先制作好薯条！");
		Sleep(1000);
		return;
	}

	getchar();
	int choice;
	printf("请选择要服务的顾客：\n");
	scanf_s("%d", &choice);
	if (choice > game->count_customers || choice < 1)
	{
		printf("选择正确的订单！\n");
		Sleep(1000);
		return;
	}

	if (game->customers[choice - 1].Want_Fries == 0)
	{
		init_Fries(&game->current_Fries);
		printf("制作错误！未能获得金币\n");
		Sleep(1000);
		return;
	}	

	if (game->customers[choice - 1].Received_Fries == 0) {
		game->daily_coins += game->Fries_price;
		printf("服务成功！获得%d金币\n", game->Fries_price);
	}
	game->customers[choice - 1].Received_Fries = 1;
	init_Fries(&game->current_Fries);
	Sleep(1000);
	return;
}

void give_cola_to(Game* game)
{
	if (!game->current_Cola.Cola_Filled) {
		printf("请先制作好可乐！");
		Sleep(1000);
		return;
	}

	getchar();
	int choice;
	printf("请选择要服务的顾客：\n");
	scanf_s("%d", &choice);
	if (choice > game->count_customers || choice < 1)
	{
		printf("选择正确的订单！\n");
		Sleep(1000);
		return;
	}

	if (game->customers[choice - 1].Want_Cola == 0)
	{
		init_Cola(&game->current_Cola);
		printf("制作错误！未能获得金币\n");
		Sleep(1000);
		return;
	}

	if (game->customers[choice - 1].Received_Cola == 0) {
		game->daily_coins += game->Cola_price;
		printf("服务成功！获得%d金币\n", game->Cola_price);
	}
	game->customers[choice - 1].Received_Cola = 1;
	init_Cola(&game->current_Cola);
	Sleep(1000);
	return;
}



//初始化游戏（开始游戏）
void init_game(Game* game)
{
	game->Game_Mainmenu = 0;
	game->Game_Shop = 0;
	game->Game_Entrance = 1;
	game->day = 0;
	game->total_coins = 500;
	game->daily_coins = 0;
	game->remaining_time = Time_Per_Day;
	game->Rollcake_price = 20;
	game->Cola_price = 10;
	game->Fries_price = 5;
	game->count_customers = game->upgrades.capacity;
	init_Inventory(&game->inventory);
	init_Upgrades(&game->upgrades);
	init_Cola(&game->current_Cola);
	init_Fries(&game->current_Fries);
	init_Rollcake(&game->current_Rollcake);
}


//主游戏部分
void print_MainMenu(Game* game)
{
	printf("[第%d天] | 时间：%ds | 金币：%d\n", game->day, game->remaining_time, game->daily_coins);
	printf("卷饼%d金币/个    可乐%d金币/杯    薯条%d金币/份\n", game->Rollcake_price, game->Cola_price, game->Fries_price);
	printf("----------------------------------------\n\n");
	print_Customer(game);
	printf("----------------------------------------\n");
	print_table(game);
	print_snack(game);
	printf("----------------------------------------\n");
	printf("[主料] 饼：%d  肉：%d\n", game->inventory.doughcake, game->inventory.meat);
	printf("[配料] 瓜：%d  酱：%d  番茄酱：%d  薯配：%d\n", game->inventory.cucumber, game->inventory.sauce, game->inventory.ketchup, game->inventory.fries_incake);
	printf("[耗材] 纸：%d  盒：%d  杯：%d\n", game->inventory.cake_package, game->inventory.fries_box, game->inventory.cola_bottle);
	printf("[小吃] 薯条：%d  可乐液：%d\n", game->inventory.fries, game->inventory.cola);
	printf("----------------------------------------\n");
	printf(">>提示：新顾客来了！\n");
	printf("----------------------------------------\n");
	printf("指令帮助：\n");
	printf("卷饼制作：[1]放饼 [2]加肉 [3]加黄瓜 [4]加沙司 [5]薯条料 [6]加番茄酱\n");
	printf("          [7]卷起 [8]包装 [9]给顾客\n");
	printf("小吃制作：[q]拿盒 [w]装薯条 [e]给顾客\n");
	printf("          [a]拿杯 [s]接可乐 [d]给顾客\n");
	printf("库存管理：[z]切肉 [x]炸薯条/补充可乐\n");
	printf("          [c]补充面饼/纸 [v]补充配料 [b]补充盒子/杯子\n");
	printf("          [0]提前结束这一天\n");
	return;
}

void show_MainMenu(Game* game)
{
	if (game->upgrades.hasGoldenPlate == 1)
	{
		game->Rollcake_price = 30;
	}
	if (game->upgrades.hasAutomeat == 1)
	{
		while (game->inventory.meat < Max_Stock)
			game->inventory.meat = Max_Stock;
	}

	for (int i = 0; i < game->count_customers; ++i)
		init_Customer(&game->customers[i]);

	while (game->Game_Mainmenu == 1)
	{
		if (game->remaining_time <= 0)
		{
			game->Game_Mainmenu = 0;
			game->Game_Entrance = 1;
			game->total_coins += game->daily_coins;
			game->count_customers = game->upgrades.capacity;
			init_Cola(&game->current_Cola);
			init_Fries(&game->current_Fries);
			init_Rollcake(&game->current_Rollcake);
			break;
		}


		clearScreen();
		game->remaining_time -= 1;
		for (int i = 0; i < game->count_customers; ++i)
		{
			game->customers[i].Patience -= 1;
			if (game->customers[i].Patience <= 0 || is_satisfied(&game->customers[i])==1)
			{
				printf("================\n");
				printf("一位顾客离开了！\n");
				printf("================\n");
				init_Customer(&game->customers[i]);
			}
		}
		print_MainMenu(game);
		printf("请输入指令: ");
		char choice;
		getchar();
		scanf_s("%c", &choice);
		switch (choice)
		{
		case '0':
			game->Game_Mainmenu = 0;
			game->Game_Entrance = 1;
			game->total_coins += game->daily_coins;
			game->count_customers = game->upgrades.capacity;
			init_Cola(&game->current_Cola);
			init_Fries(&game->current_Fries);
			init_Rollcake(&game->current_Rollcake);
			break;
		case '1':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.doughcake == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_Doughcake = 1;
			game->inventory.doughcake -= 1;
			printf("已放置卷饼！\n");
			Sleep(1000);
			break;
		case '2':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.meat == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_HasMeat = 1;
			game->inventory.meat -= 1;
			printf("已添加肉！\n");
			Sleep(1000);
			break;
		case '3':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.cucumber == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_HasCucumber = 1;
			game->inventory.cucumber -= 1;
			printf("已添加黄瓜！\n");
			Sleep(1000);
			break;
		case '4':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.sauce == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_HasSause = 1;
			game->inventory.sauce -= 1;
			printf("已添加沙司！\n");
			Sleep(1000);
			break;
		case '5':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.fries_incake == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_HasFries = 1;
			game->inventory.fries_incake -= 1;
			printf("已添加薯条！\n");
			Sleep(1000);
			break;
		case '6':
			if (game->current_Rollcake.Rollcake_Rolled == 1)
			{
				printf("卷饼已经卷好了！\n");
				Sleep(1000);
				break;
			}
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.ketchup == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_HasKetchup = 1;
			game->inventory.ketchup -= 1;
			printf("已添加番茄酱！\n");
			Sleep(1000);
			break;
		case '7':
			if (game->current_Rollcake.Rollcake_Doughcake == 0)
			{
				printf("请先放置面饼！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_Rolled = 1;
			printf("已卷起卷饼！\n");
			Sleep(1000);
			break;
		case '8':
			if ((game->current_Rollcake.Rollcake_Doughcake == 0) || (game->current_Rollcake.Rollcake_Rolled == 0))
			{
				printf("请先制作好面饼！\n");
				Sleep(1000);
				break;
			}
			game->current_Rollcake.Rollcake_Packaged = 1;
			printf("已包装好！\n");
			Sleep(1000);
			break;
		case '9':
			give_rollcake_to(game);
			break;

		case 'q':
			if (game->inventory.fries_box == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Fries.Fries_HasBox = 1;
			printf("已放置薯条盒！\n");
			Sleep(1000);
			break;
		case 'w':
			if (game->current_Fries.Fries_HasBox == 0)
			{
				printf("请先放置薯条盒！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.fries == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Fries.Fries_Filled = 1;
			game->inventory.fries -= 1;
			printf("已添加薯条！\n");
			Sleep(1000);
			break;
		case 'e':
			give_fries_to(game);
			break;
		case 'a':
			if (game->inventory.cola_bottle == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Cola.Cola_HasBottle = 1;
			printf("已放置可乐杯！\n");
			Sleep(1000);
			break;
		case 's':
			if (game->current_Cola.Cola_HasBottle == 0)
			{
				printf("请先放置可乐杯！\n");
				Sleep(1000);
				break;
			}
			if (game->inventory.cola == 0)
			{
				printf("库存已耗尽！\n");
				Sleep(1000);
				break;
			}
			game->current_Cola.Cola_Filled = 1;
			game->inventory.cola -= 1;
			printf("已添加可乐！\n");
			Sleep(1000);
			break;
		case 'd':
			give_cola_to(game);
			break;

		case 'z':
			game->inventory.meat = 10;
			printf("已切好肉！\n");
			Sleep(1000);
			break;
		case 'x':
			game->inventory.fries = 10;
			game->inventory.cola = 10;
			printf("补充薯条和可乐！\n");
			Sleep(1000);
			break;
		case 'c':
			game->inventory.cake_package = 10;
			game->inventory.doughcake = 10;
			printf("补充面饼和包装纸！\n");
			Sleep(1000);
			break;
		case 'v':
			game->inventory.cucumber = 10;
			game->inventory.fries_incake = 10;
			game->inventory.ketchup = 10;
			game->inventory.sauce = 10;
			printf("补充配料！\n");
			Sleep(1000);
			break;
		case 'b':
			game->inventory.cola_bottle = 10;
			game->inventory.fries_box = 10;
			printf("补充薯条盒和可乐杯！\n");
			Sleep(1000);
			break;

		default:
			break;
		}
	}
}

//游戏入口
void show_Entrance(Game* game) {
	clearScreen();
	printf("========================================\n");
	printf("          沙威玛传奇(控制台版）         \n");
	printf("========================================\n");
	printf("累计金币: %d\n", game->total_coins);
	printf("进行局数: %d\n", game->day);
	printf("店铺升级: ");
	print_upgrades(game);
	printf("----------------------------------------\n");
	printf("1. 开始新的一天\n");
	printf("2. 购买升级\n");
	printf("3. 退出游戏\n");
	printf("----------------------------------------\n");
	printf("请输入选项: ");
	int choice;
	scanf_s("%d", &choice);

	switch (choice) {
	case 1:
		game->Game_Mainmenu = 1;
		game->Game_Entrance = 0;
		game->remaining_time = Time_Per_Day;
		game->daily_coins = 0;
		game->day += 1;
		init_Inventory(&game->inventory);
		clearScreen();
		break;
	case 2:
		game->Game_Shop = 1;
		game->Game_Entrance = 0;
		clearScreen();
		show_Shop(game);
		break;
	case 3:
		game->Game_Entrance = 0;
		clearScreen();
		break;
	default:
		break;
	}
}

//主函数
int main() {
	srand(GetTickCount64());
	Game game;
	init_game(&game);

	game.count_customers = game.upgrades.capacity;
	for (int i = 0; i < game.count_customers; ++i) {
		init_Customer(&game.customers[i]);
	}

	while (!(game.Game_Mainmenu == 0 and game.Game_Shop == 0 and game.Game_Entrance == 0))
	{
		if (game.Game_Mainmenu == 1) {
			show_MainMenu(&game);
		}
		else if (game.Game_Entrance == 1) {
			show_Entrance(&game);
		}
		else if (game.Game_Shop == 1) {
			show_Shop(&game);
		}
	}
	printf("===================\n");
	printf("感谢游玩沙威玛传奇！\n");
	printf("===================\n");
	return 0;
}