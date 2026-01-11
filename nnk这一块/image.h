#pragma once
#pragma once


#include <easyx.h>
#include <graphics.h> // EasyX 图形库的头文件
//#include"data.h"
#include <stdint.h> // 用于明确的整数类型定义

#define SCREEN_WIDE 600
#define SCREEN_HIGH 600
// 在指定位置绘制图片
void drawimg(int x, int y, IMAGE* src)
{
    // 窗口缓冲区指针
    DWORD* pwin = GetImageBuffer();
    // 图片缓冲区指针
    DWORD* psrc = GetImageBuffer(src);
    // 窗口宽高
    int win_w = getwidth();
    int win_h = getheight();
    // 图片宽高
    int src_w = src->getwidth();
    int src_h = src->getheight();

    // 计算贴图的实际长宽
    int real_w = (x + src_w > win_w) ? win_w - x : src_w;
    int real_h = (y + src_h > win_h) ? win_h - y : src_h;


    // 处理x或y为负的情况
    if (x < 0)
    {
        psrc -= x;
        real_w += x;
        x = 0;
    }
    if (y < 0)
    {
        psrc -= (src_w * y);
        real_h += y;
        y = 0;
    }

    // 修正贴图起始位置
    pwin += (win_w * y + x);

    // 实现透明贴图
    for (int iy = 0; iy < real_h; iy++)
    {
        for (int ix = 0; ix < real_w; ix++)
        {
            byte a = (byte)(psrc[ix] >> 24); // 计算透明通道的值
            if (a > 0)
            { // 只有当alpha值大于0时才进行绘制
                pwin[ix] = psrc[ix];
            }
        }
        pwin += win_w; // 换到下一行窗口缓冲区
        psrc += src_w; // 换到下一行图片缓冲区
    }
}



// 在指定位置绘制指定大小的图片片段
void drawimg(int x, int y, IMAGE* src, int srcX, int srcY, int dstW, int dstH)
{
    // 变量初始化
    DWORD* pwin = (DWORD*)GetImageBuffer(); // 窗口缓冲区指针 
    DWORD* psrc = (DWORD*)GetImageBuffer(src); // 图片缓冲区指针
    int win_w = getwidth(); // 窗口宽高
    int win_h = getheight(); // 窗口宽高
    int src_w = src->getwidth(); // 图片宽高
    int src_h = src->getheight(); // 图片宽高

    if (src_w < srcX + dstW)
        dstW = src_w - srcX;

    if (src_h < srcY + dstH)
        dstH = src_h - srcY;

    // 计算贴图的实际长宽
    int real_w = (x + dstW > win_w) ? win_w - x : dstW;
    int real_h = (y + dstH > win_h) ? win_h - y : dstH;


    // 处理 x 或 y 为负的情况
    if (x < 0)
    {
        psrc += srcX - x;
        real_w += x;
        x = 0;
    }
    if (y < 0)
    {
        psrc += src_w * (srcY - y);
        real_h += y;
        y = 0;
    }

    // 修正源图像的起始位置
    psrc += srcY * src_w + srcX;

    // 修正目标窗口的起始位置
    pwin += y * win_w + x;

    // 确保绘制区域在图像和窗口范围内
    if (real_w <= 0 || real_h <= 0) return;

    // 实现透明贴图
    for (int iy = 0; iy < real_h; iy++)
    {
        for (int ix = 0; ix < real_w; ix++)
        {
            DWORD srcPixel = psrc[ix]; // 源像素
            BYTE a = (BYTE)(srcPixel >> 24); // 提取 Alpha 通道

            if (a > 0)
            {
                // 计算最终颜色
                BYTE srcR = (BYTE)(srcPixel >> 16);
                BYTE srcG = (BYTE)(srcPixel >> 8);
                BYTE srcB = (BYTE)(srcPixel);

                DWORD dstPixel = pwin[ix]; // 目标像素
                BYTE dstR = (BYTE)(dstPixel >> 16);
                BYTE dstG = (BYTE)(dstPixel >> 8);
                BYTE dstB = (BYTE)(dstPixel);

                // 计算混合后的颜色
                BYTE finalR = (srcR * a + dstR * (255 - a)) / 255;
                BYTE finalG = (srcG * a + dstG * (255 - a)) / 255;
                BYTE finalB = (srcB * a + dstB * (255 - a)) / 255;

                // 更新目标像素
                pwin[ix] = (finalR << 16) | (finalG << 8) | finalB;
            }
        }
        pwin += win_w; // 移动到下一行窗口缓冲区
        psrc += src_w; // 移动到下一行图片缓冲区
    }
}



DWORD bilinearInterpolate(DWORD* psrc, int src_w, int src_h, float fx, float fy);

void drawimg(int x, int y, int drawx, int drawy, IMAGE* src, int srcX, int srcY, int dstW, int dstH)
{
    // 变量初始化
    DWORD* pwin = (DWORD*)GetImageBuffer(); // 窗口缓冲区指针 
    DWORD* psrc = (DWORD*)GetImageBuffer(src); // 源图片缓冲区指针
    int win_w = getwidth(); // 窗口宽度
    int win_h = getheight(); // 窗口高度
    // 直接使用新版EasyX的public成员函数getwidth()/getheight()
    int src_w = src->getwidth(); // 源图片总宽度
    int src_h = src->getheight(); // 源图片总高度

    // 1. 限制裁剪区域在源图片范围内（修正原始裁剪的宽高）
    if (srcX < 0) srcX = 0;
    if (srcY < 0) srcY = 0;
    if (srcX + dstW > src_w) dstW = src_w - srcX;
    if (srcY + dstH > src_h) dstH = src_h - srcY;
    // 裁剪区域无效则直接返回
    if (dstW <= 0 || dstH <= 0) return;

    // 2. 限制绘制的目标尺寸（避免负数）
    if (drawx <= 0) drawx = 1;
    if (drawy <= 0) drawy = 1;

    // 3. 计算窗口中实际可绘制的区域（防止超出窗口边界）
    int real_drawx = (x + drawx > win_w) ? win_w - x : drawx;
    int real_drawy = (y + drawy > win_h) ? win_h - y : drawy;
    if (real_drawx <= 0 || real_drawy <= 0) return;

    // 4. 处理绘制起始坐标为负的情况（偏移绘制区域）
    int offset_x = 0, offset_y = 0;
    if (x < 0)
    {
        offset_x = -x; // 源缩放区域的起始x偏移
        real_drawx += x; // 减少绘制宽度
        x = 0;
        // 防止offset_x超出目标绘制尺寸
        if (offset_x >= drawx) return;
    }
    if (y < 0)
    {
        offset_y = -y; // 源缩放区域的起始y偏移
        real_drawy += y; // 减少绘制高度
        y = 0;
        if (offset_y >= drawy) return;
    }

    // 5. 计算缩放比例（源裁剪区域 → 目标绘制区域）
    float scale_x = (float)dstW / drawx; // 水平缩放比例
    float scale_y = (float)dstH / drawy; // 垂直缩放比例

    // 6. 修正窗口缓冲区的起始位置
    pwin += y * win_w + x;

    // 7. 逐像素绘制（双线性插值缩放 + 透明混合）
    for (int iy = 0; iy < real_drawy; iy++)
    {
        // 计算当前绘制行对应源图片的y坐标（包含偏移和缩放）
        float src_y = srcY + (iy + offset_y) * scale_y;
        for (int ix = 0; ix < real_drawx; ix++)
        {
            // 计算当前绘制列对应源图片的x坐标（包含偏移和缩放）
            float src_x = srcX + (ix + offset_x) * scale_x;

            // 双线性插值获取源像素颜色
            DWORD srcPixel = bilinearInterpolate(psrc, src_w, src_h, src_x, src_y);
            BYTE a = (BYTE)(srcPixel >> 24); // 提取Alpha通道

            if (a > 0)
            {
                // 拆分源像素的RGBA
                BYTE srcR = (BYTE)(srcPixel >> 16);
                BYTE srcG = (BYTE)(srcPixel >> 8);
                BYTE srcB = (BYTE)(srcPixel);

                // 获取目标窗口的原始像素
                DWORD dstPixel = pwin[ix];
                BYTE dstR = (BYTE)(dstPixel >> 16);
                BYTE dstG = (BYTE)(dstPixel >> 8);
                BYTE dstB = (BYTE)(dstPixel);

                // Alpha混合计算最终颜色
                BYTE finalR = (srcR * a + dstR * (255 - a)) / 255;
                BYTE finalG = (srcG * a + dstG * (255 - a)) / 255;
                BYTE finalB = (srcB * a + dstB * (255 - a)) / 255;

                // 更新窗口像素
                pwin[ix] = (finalR << 16) | (finalG << 8) | finalB;
            }
        }
        // 移动到下一行缓冲区
        pwin += win_w;
    }
}



// ========== 实现双线性插值辅助函数 ==========
DWORD bilinearInterpolate(DWORD* psrc, int src_w, int src_h, float fx, float fy)
{
    // 限制坐标在图片范围内（手动判断，兼容所有编译器）
    fx = fx < 0 ? 0 : (fx > src_w - 1 ? src_w - 1 : fx);
    fy = fy < 0 ? 0 : (fy > src_h - 1 ? src_h - 1 : fy);

    // 获取四个相邻的像素坐标
    int x1 = (int)fx;
    int y1 = (int)fy;
    int x2 = (x1 + 1) < src_w ? x1 + 1 : x1;
    int y2 = (y1 + 1) < src_h ? y1 + 1 : y1;

    // 计算小数部分
    float dx = fx - x1;
    float dy = fy - y1;

    // 获取四个相邻像素的颜色
    DWORD c11 = psrc[y1 * src_w + x1];
    DWORD c12 = psrc[y2 * src_w + x1];
    DWORD c21 = psrc[y1 * src_w + x2];
    DWORD c22 = psrc[y2 * src_w + x2];

    // 拆分RGBA通道的lambda函数
    auto getChannel = [](DWORD color, int channel) -> float {
        switch (channel)
        {
        case 0: return (float)((color >> 24) & 0xFF); // Alpha
        case 1: return (float)((color >> 16) & 0xFF); // Red
        case 2: return (float)((color >> 8) & 0xFF);  // Green
        case 3: return (float)(color & 0xFF);         // Blue
        default: return 0.0f;
        }
        };

    // 双线性插值计算每个通道
    auto interpolate = [&](int channel) -> uint8_t {
        float v1 = getChannel(c11, channel) * (1 - dx) + getChannel(c21, channel) * dx;
        float v2 = getChannel(c12, channel) * (1 - dx) + getChannel(c22, channel) * dx;
        float v = v1 * (1 - dy) + v2 * dy;
        // 限制值在0-255之间
        v = v < 0 ? 0 : (v > 255 ? 255 : v);
        return (uint8_t)v;
        };

    // 合并通道
    uint8_t a = interpolate(0);
    uint8_t r = interpolate(1);
    uint8_t g = interpolate(2);
    uint8_t b = interpolate(3);

    return (a << 24) | (r << 16) | (g << 8) | b;
}