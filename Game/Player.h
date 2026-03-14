#pragma once
#include<vector>
#include<graphics.h>
#include<conio.h>
#include<string>
const int PLAYER_PNGS = 6;
extern void putimage_alpha(int,int,IMAGE*);
class Player//定义玩家类
{
private:
	IMAGE player_left[PLAYER_PNGS];//玩家左面的图片
	IMAGE player_right[PLAYER_PNGS];//玩家右面的图片
	
public:
	bool use = true;
	int x = 500;//对象的x坐标
	int y = 500;//对象的y坐标
	const int PLAYER_SPEED = 3;//移动速度
	//Player构造函数用来加载图片数组
	Player() {
		//左边
		for (int i = 0; i <= 5; i++) {
			std::wstring str = L"img/player_left_" + std::to_wstring(i) + L".png";
			loadimage(&player_left[i], str.c_str());
		}
		//右边
		for (int i = 0; i <= 5; i++) {
			std::wstring str = L"img/player_right_" + std::to_wstring(i) + L".png";
			loadimage(&player_right[i], str.c_str());
		}
	}
	//智能判断左右
	void animate(int n) {
		if(use == false)
			putimage_alpha(x, y, &player_left[n]);
		if(use == true)
			putimage_alpha(x, y, &player_right[n]);
	}
};
