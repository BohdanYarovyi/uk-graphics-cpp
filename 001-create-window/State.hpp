#pragma once

#include "Win32Graphics.hpp"
#include "GraphicsMath.hpp"

struct InputState
{
	b32 wDown;
	b32 sDown;
	b32 aDown;
	b32 dDown;
	b32 spaceDown;
	b32 ctrlDown;
	b32 mouseDown;

	b32 mouseWasDown;
	v2 lastMousePos;
};

struct CameraState
{
	v3 pos;
	f32 yaw;
	f32 pitch;
};

struct global_state
{
	b32 isRunning;
	HWND windowHandle;
	HDC deviceContext;
	u32 frameBufferWidth;
	u32 frameBufferHeight;
	u32* frameBufferPixels;
	f32* depthBuffer;

	f32 currentAngle;
	InputState inputState;
	CameraState cameraState;
};