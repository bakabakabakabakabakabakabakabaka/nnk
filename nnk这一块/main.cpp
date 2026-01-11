
#include<stdio.h>
#include<easyx.h>
#include<conio.h>
#include<time.h>
#include<WinUser.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
#include"image.h"
#include<graphics.h>
//#include"drawimg.h"
#include <windows.h>
#include"data.h"
#include"nnk.h"

/*
#define IMAGE_WIDE 4096
#define IMAGE_HIGH 2048

#define IMAGE_SQUARE 512

#define IMAGE_WIDE_NUM IMAGE_WIDE/IMAGE_SQUARE
#define IMAGE_HIGH_NUM IMAGE_HIGH/IMAGE_SQUARE
#define IMAGE_PIECE IMAGE_WIDE_NUM * IMAGE_HIGH_NUM

*/

int press_key = 0;
IMAGE nnkimage;


int main()
{
	start();
	initgraph(IMAGE_WIDE/4, IMAGE_HIGH/4, 0);

	loadimage(&nnk.image, L"nnk.png", IMAGE_WIDE, IMAGE_HIGH);

	nnk_rand();
	int m = 0;
	for (int i = 0; i < nnk.high_piece; i++)
		for (int j = 0; j < nnk.wide_piece; j++)
		{
			nnk.array_two[i][j] = nnk.array_one[m++];
			if (nnk.array_one[m-1] == -1)
			{
				nnk.no_image = m - 1;
			}
			printf("%d ", nnk.array_one[m-1]);

		}
	update_draw();
to:
	complete = 0;
	while(complete==0)
	{
		if (GetAsyncKeyState(VK_UP) || GetAsyncKeyState('w') || GetAsyncKeyState('W'))
			press_key = 8;
		if (GetAsyncKeyState(VK_DOWN) || GetAsyncKeyState('s') || GetAsyncKeyState('S'))
			press_key = 2;
		if (GetAsyncKeyState(VK_LEFT) || GetAsyncKeyState('a') || GetAsyncKeyState('A'))
			press_key = 4;
		if (GetAsyncKeyState(VK_RIGHT) || GetAsyncKeyState('d') || GetAsyncKeyState('D'))
			press_key = 6;

		//if (GetAsyncKeyState('q') || GetAsyncKeyState('Q'))complete = 1;
/*
		if (GetAsyncKeyState('e') || GetAsyncKeyState('E'))
		{
			for (int i = 0; i < nnk.high_piece; i++)
			{
				for (int j = 0; j < nnk.wide_piece; j++)
				{
						nnk.array_two[i][j] = nnk.wide_piece * i + j;
				}
			}

		}*/

		if (press_key != 0)
		{
			int ret = change(nnk.no_image, press_key);
			if (ret != -1) 
			{
				nnk.no_image = ret;
				//update_draw();
				update_draw3(nnk.no_image, press_key);
			}
			press_key = 0;
			Sleep(100);

			int sum = 0;
			for (int i = 0; i < nnk.high_piece; i++)
			{
				for (int j = 0; j < nnk.wide_piece; j++)
				{
					if(i!= nnk.high_piece-1 || j!= nnk.wide_piece-1)
					sum += (nnk.array_two[i][j] != nnk.wide_piece * i + j);
				}
			}
			if (sum == 0)complete = 1;
		}

	}
	printf("success\n");
	MessageBox(
		NULL,                // 父窗口（NULL表示桌面）
		L"拼接完成！",             // 弹窗内容（L表示宽字符，支持中文）
		L"你做的很好   ",             // 弹窗标题
		MB_OK | MB_SYSTEMMODAL // 按钮类型 + 系统模态（置顶标志）
		// 可选：添加信息图标，更友好：MB_OK | MB_SYSTEMMODAL | MB_ICONINFORMATION
	);

	system("pause");


	for (int i = 0; i < nnk.high_piece; i++)
	{
		for (int j = 0; j < nnk.wide_piece; j++)
		{
			//if (i != nnk.high_piece - 1 && j != nnk.wide_piece - 1)
				printf("%d %d",nnk.array_two[i][j], nnk.wide_piece * i + j);
			
		}printf("\n");
	}
	for (int i = 0; i < nnk.high_piece; i++)
	{
		for (int j = 0; j < nnk.wide_piece; j++)
		{
			//if (i != nnk.high_piece - 1 || j != nnk.wide_piece - 1)
			printf("%d %d", nnk.array_two[i][j], nnk.wide_piece * i + j);

		}printf("\n");
	}
	goto to;
	
	return 0;
}