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
//#include"drawimg.h"
#include <windows.h>



#define IMAGE_WIDE 4096
#define IMAGE_HIGH 2048

#define IMAGE_SQUARE 512

#define IMAGE_WIDE_NUM IMAGE_WIDE/IMAGE_SQUARE
#define IMAGE_HIGH_NUM IMAGE_HIGH/IMAGE_SQUARE
#define IMAGE_PIECE IMAGE_WIDE_NUM * IMAGE_HIGH_NUM

int complete = 0;

struct nnk
{
	int wide;//ÊÇ·ñ´æ»î
	int high;
	int piece_high_wide;
	int wide_piece;
	int high_piece;
	int sum_piece;
	int array_one[IMAGE_WIDE_NUM* IMAGE_HIGH_NUM];
	int array_two[IMAGE_HIGH_NUM][IMAGE_WIDE_NUM];
	int no_image;
	IMAGE image;
}nnk;

