#pragma once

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
#include <windows.h>
#include"data.h"

/*
#define IMAGE_WIDE 4096
#define IMAGE_HIGH 2048

#define IMAGE_SQUARE 512

#define IMAGE_WIDE_NUM IMAGE_WIDE/IMAGE_SQUARE
#define IMAGE_HIGH_NUM IMAGE_HIGH/IMAGE_SQUARE
#define IMAGE_PIECE IMAGE_WIDE_NUM * IMAGE_HIGH_NUM
*/


void start()
{
	nnk.wide= IMAGE_WIDE;//是否存活
	nnk.high= IMAGE_HIGH;
	nnk.piece_high_wide = IMAGE_SQUARE;
	nnk.wide_piece= IMAGE_WIDE_NUM;
	nnk.high_piece= IMAGE_HIGH_NUM;
	nnk.sum_piece = nnk.wide_piece * nnk.high_piece;
	nnk.no_image=-1;
	printf("%d\n",nnk.wide);

}

void nnk_rand()
{
	int a[IMAGE_PIECE];
	for (int i = 0; i < IMAGE_PIECE; i++)
	{
		a[i] = i;
		nnk.array_one[i] = -1;

	}
	srand((unsigned int)time(NULL));

	for(int i=0;i< IMAGE_PIECE-1;i++)
	{
		int m;
		do
		{
			m = rand() % (IMAGE_PIECE-1);
		}
		while (nnk.array_one[m] != -1);

		nnk.array_one[m] = i;
	}

}


void update_draw()
{
	
	BeginBatchDraw();

	for (int i = 0; i < nnk.high_piece; i++)
	{
		for (int j = 0; j < nnk.wide_piece; j++)
		{
			if (nnk.array_two[i][j] != -1)
			{
				int image_point = nnk.array_two[i][j];


				drawimg(j * IMAGE_SQUARE / 4, i * IMAGE_SQUARE / 4,
					128,128,
					&nnk.image,
					IMAGE_SQUARE * (image_point % nnk.wide_piece),
					IMAGE_SQUARE * (image_point / nnk.wide_piece),
					IMAGE_SQUARE, IMAGE_SQUARE);
			}
			else
			{
				setfillcolor(RGB(0, 0, 0)); // RGB(红, 绿, 蓝)，三个分量都为0是黑色
				solidrectangle(j * IMAGE_SQUARE / 4, i * IMAGE_SQUARE / 4, (j + 1) * IMAGE_SQUARE / 4, (i + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
			}


		}
		FlushBatchDraw();//刷新
	}
}

int change(int no_image,int press_key)
{
	int x = no_image % nnk.wide_piece;
	int y = no_image / nnk.wide_piece;
	if (x == nnk.wide_piece - 1 && press_key == 4 ||
		x == 0 && press_key == 6 ||
		y == nnk.high_piece - 1 && press_key == 8 ||
		y == 0 && press_key == 2
		)
		return -1;
	else
	{
		switch (press_key)
		{
		case 2:
			nnk.array_two[y][x] = nnk.array_two[y - 1][x];
			nnk.array_two[y - 1][x] = -1;
			no_image -= nnk.wide_piece;
			break;
		case 8:
			nnk.array_two[y][x] = nnk.array_two[y + 1][x];
			nnk.array_two[y + 1][x] = -1;
			no_image += nnk.wide_piece;
			break;
		case 4:
			nnk.array_two[y][x] = nnk.array_two[y][x + 1];
			nnk.array_two[y][x + 1] = -1;
			no_image += 1;
			break;
		case 6:
			nnk.array_two[y][x] = nnk.array_two[y][x - 1];
			nnk.array_two[y][x - 1] = -1;
			no_image -= 1;
			break;
			

		}
	}
	return no_image;
}

void update_draw2(int no_image, int press_key)
{
	int x = no_image % nnk.wide_piece;
	int y = no_image / nnk.wide_piece;

	BeginBatchDraw();
	int image_point ;
	switch (press_key)
	{
	case 2:
		image_point = nnk.array_two[y+1][x];
		break;
	case 8:
		image_point = nnk.array_two[y -1][x];
		break;
	case 4:
		image_point = nnk.array_two[y ][x-1];
		break;
	case 6:
		image_point = nnk.array_two[y ][x+1];
		break;


	}


	for (int ds = 0; ds <= 128; ds +=8)
	{
		setfillcolor(RGB(0, 0, 0)); // RGB(红, 绿, 蓝)，三个分量都为0是黑色
		solidrectangle(x * IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4, (y + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
		
		switch (press_key)
		{
		case 2:
			solidrectangle(x * IMAGE_SQUARE / 4, (y+1)*IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4, ((y + 1) + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
			drawimg(x * IMAGE_SQUARE / 4, (y+1)*IMAGE_SQUARE / 4 - 128 + ds,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 8:
			solidrectangle(x * IMAGE_SQUARE / 4, (y-1)*IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4, ((y - 1) + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
			drawimg(x * IMAGE_SQUARE / 4, (y - 1) * IMAGE_SQUARE / 4 +128 - ds,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 4:
			solidrectangle((x-1)*IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, (x) * IMAGE_SQUARE / 4, (y + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
			drawimg((x-1)*IMAGE_SQUARE / 4 + 128 - ds, y * IMAGE_SQUARE / 4,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 6:
			solidrectangle((x ) * IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, ((x) + 1) * IMAGE_SQUARE / 4, (y + 1) * IMAGE_SQUARE / 4); // 绘制实心黑色矩形
			drawimg((x + 1) * IMAGE_SQUARE / 4 - 128 + ds, y * IMAGE_SQUARE / 4,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;


		}
		
		




			


		
		FlushBatchDraw();//刷新
		Sleep(4);
	}
}

void update_draw3(int no_image, int press_key)
{
	int x = no_image % nnk.wide_piece;
	int y = no_image / nnk.wide_piece;

	BeginBatchDraw();
	int image_point;
	switch (press_key)
	{
	case 2:
		image_point = nnk.array_two[y + 1][x];
		break;
	case 8:
		image_point = nnk.array_two[y - 1][x];
		break;
	case 4:
		image_point = nnk.array_two[y][x - 1];
		break;
	case 6:
		image_point = nnk.array_two[y][x + 1];
		break;


	}


	for (int ds = 0; ds <= 128; ds += 8)
	{
		setfillcolor(RGB(0, 0, 0)); // RGB(红, 绿, 蓝)，三个分量都为0是黑色
		solidrectangle(x * IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4-1, (y + 1) * IMAGE_SQUARE / 4-1); // 绘制实心黑色矩形

		switch (press_key)
		{
		case 2:
			solidrectangle(x * IMAGE_SQUARE / 4, (y + 1) * IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4-1, ((y + 1) + 1) * IMAGE_SQUARE / 4-1); // 绘制实心黑色矩形
			drawimg(x * IMAGE_SQUARE / 4, (y + 1) * IMAGE_SQUARE / 4 - 128 + ds,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 8:
			solidrectangle(x * IMAGE_SQUARE / 4, (y - 1) * IMAGE_SQUARE / 4, (x + 1) * IMAGE_SQUARE / 4-1, ((y - 1) + 1) * IMAGE_SQUARE / 4-1); // 绘制实心黑色矩形
			drawimg(x * IMAGE_SQUARE / 4, (y - 1) * IMAGE_SQUARE / 4 + 128 - ds,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 4:
			solidrectangle((x - 1) * IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, (x)*IMAGE_SQUARE / 4-1, (y + 1) * IMAGE_SQUARE / 4-1); // 绘制实心黑色矩形
			drawimg((x - 1) * IMAGE_SQUARE / 4 + 128 - ds, y * IMAGE_SQUARE / 4,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;

		case 6:
			solidrectangle((x)*IMAGE_SQUARE / 4, y * IMAGE_SQUARE / 4, ((x)+1) * IMAGE_SQUARE / 4-1, (y + 1) * IMAGE_SQUARE / 4-1); // 绘制实心黑色矩形
			drawimg((x + 1) * IMAGE_SQUARE / 4 - 128 + ds, y * IMAGE_SQUARE / 4,
				128, 128,
				&nnk.image,
				IMAGE_SQUARE * (image_point % nnk.wide_piece),
				IMAGE_SQUARE * (image_point / nnk.wide_piece),
				IMAGE_SQUARE, IMAGE_SQUARE);
			break;


		}










		FlushBatchDraw();//刷新
		Sleep(4);
	}
}