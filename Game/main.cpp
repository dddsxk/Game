#include "Player.h"
#pragma comment(lib,"MSIMG32.LIB")
bool UP = false;
bool DOWN = false;
bool LEFT = false;
bool RIGHT = false;
inline void putimage_alpha(int x, int y, IMAGE* img)
{
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(NULL), x, y, w, h, GetImageHDC(img),
		0, 0, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });
}
int false_animate = 0;//动画帧
int animate = 0;//应该用第几幅照片
int main()
{
	initgraph(1280, 720);
	bool running = true;

	ExMessage msg;
	IMAGE background;

	loadimage(&background, _T("img/background.png"));//背景加载

	BeginBatchDraw();
	int swap_animate = 0;
	while (running) 
	{
		DWORD start_time = GetTickCount();
		//上下左右键处理：
		while (peekmessage(&msg))
		{
			if (msg.message == WM_KEYDOWN)
			{
				switch (msg.vkcode)
				{
				case 'W':
					UP = true;
					break;
				case 'S':
					DOWN = true;
					break;
				case 'A':
					LEFT = true;
					break;
				case 'D':
					RIGHT = true;
					break;
				}
			}
			else if (msg.message == WM_KEYUP)
			{
				switch (msg.vkcode)
				{
				case 'W':
					UP = false;
					break;
				case 'S':
					DOWN = false;
					break;
				case 'A':
					LEFT = false;
					break;
				case 'D':
					RIGHT = false;
					break;
				}
			}
		}
		//按键处理后的移动：
		static Player player;
		if (UP) player.y -= player.PLAYER_SPEED;
		if (DOWN) player.y += player.PLAYER_SPEED;
		
		if (LEFT) {
			player.x -= player.PLAYER_SPEED;
			player.use = false;
		}
		
		if (RIGHT) {
			player.x += player.PLAYER_SPEED;
			player.use = true;
		}
		//动画计时器
		static DWORD count = 0;//总帧
		if (++count % 5 == 0)
			false_animate++;
		animate = false_animate % 6;
		cleardevice();
		//背景放置
		putimage(0, 0, &background);
		//其他对象写在下面：
		player.animate(animate);

		FlushBatchDraw();
		DWORD end_time = GetTickCount();
		DWORD delta_time = end_time - start_time;
		if (delta_time < 1000 / 144)
			Sleep(1000 / 144 - delta_time);
	}
	EndBatchDraw();
}