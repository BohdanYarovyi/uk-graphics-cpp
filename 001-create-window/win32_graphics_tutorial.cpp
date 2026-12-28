#define NOMINMAX

#include <windows.h>
#include <windowsx.h>
#include <cmath>
#include <numbers>
#include <algorithm>
#include <cassert>

#include "Win32Graphics.hpp"
#include "GraphicsMath.hpp"
#include "State.hpp"

global global_state globalState;

v2 ndcToPixels(v2 ndcPos)
{
	v2 result = {};
	u32 frameWidth = globalState.frameBufferWidth;
	u32 frameHeight = globalState.frameBufferHeight;
	result = 0.5f * (ndcPos + V2(1)) * V2(frameWidth, frameHeight);
	return result;
}

f32 crossProduct2D(v2 a, v2 b)
{
	return a.x * b.y - a.y * b.x;
}

void drawTriangle(v3 modelVertex0, v3 modelVertex1, v3 modelVertex2, v3 color0, v3 color1, v3 color2, m4 transform)
{
	using std::min;
	using std::max;
	using std::round;

	v4 transformedPoint0 = (transform * V4(modelVertex0, 1.0f));
	v4 transformedPoint1 = (transform * V4(modelVertex1, 1.0f));
	v4 transformedPoint2 = (transform * V4(modelVertex2, 1.0f));

	transformedPoint0.xyz /= transformedPoint0.w;
	transformedPoint1.xyz /= transformedPoint1.w;
	transformedPoint2.xyz /= transformedPoint2.w;

	v2 pointA = ndcToPixels(transformedPoint0.xy);
	v2 pointB = ndcToPixels(transformedPoint1.xy);
	v2 pointC = ndcToPixels(transformedPoint2.xy);

	i32 minX = min((i32)pointC.x, min((i32)pointA.x, (i32)pointB.x));
	i32 minY = min((i32)pointC.y, min((i32)pointA.y, (i32)pointB.y));
	i32 maxX = max((i32)round(pointC.x), max((i32)round(pointA.x), (i32)round(pointB.x)));
	i32 maxY = max((i32)round(pointC.y), max((i32)round(pointA.y), (i32)round(pointB.y)));

	minX = max(minX, 0);
	minY = max(minY, 0);
	maxX = min(maxX, (i32)globalState.frameBufferWidth - 1);
	maxY = min(maxY, (i32)globalState.frameBufferHeight - 1);

	v2 edge0 = pointB - pointA;
	v2 edge1 = pointC - pointB;
	v2 edge2 = pointA - pointC;
	
	f32 baryCentricDiv = crossProduct2D(pointC - pointA, edge0);

	b32 isTopLeft0 = (edge0.x >= 0.0f && edge0.y > 0.0f) || (edge0.x > 0.0f && edge0.y == 0);
	b32 isTopLeft1 = (edge1.x >= 0.0f && edge1.y > 0.0f) || (edge1.x > 0.0f && edge1.y == 0);
	b32 isTopLeft2 = (edge2.x >= 0.0f && edge2.y > 0.0f) || (edge2.x > 0.0f && edge2.y == 0);

	for (i32 y = minY; y <= maxY; y++)
	{
		for (i32 x = minX; x <= maxX; x++)
		{
			v2 pixelPoint = V2(x, y) + V2(0.5);

			v2 pixelEdge0 = pixelPoint - pointA;
			v2 pixelEdge1 = pixelPoint - pointB;
			v2 pixelEdge2 = pixelPoint - pointC;

			f32 crossLength0 = crossProduct2D(pixelEdge0, edge0);
			f32 crossLength1 = crossProduct2D(pixelEdge1, edge1);
			f32 crossLength2 = crossProduct2D(pixelEdge2, edge2);

			if ((crossLength0 > 0.0f || crossLength0 == 0 && isTopLeft0) && 
				(crossLength1 > 0.0f || crossLength1 == 0 && isTopLeft1) && 
				(crossLength2 > 0.0f || crossLength2 == 0 && isTopLeft2))
			{
				u32 pixelId = y * globalState.frameBufferWidth + x;

				f32 T0 = crossLength1 / baryCentricDiv;
				f32 T1 = crossLength2 / baryCentricDiv;
				f32 T2 = 1 - T0 - T1;
				f32 depth;

				depth = transformedPoint0.z * T0 + transformedPoint1.z * T1 + transformedPoint2.z * T2;
				b32 isNotTooNear = depth >= 0.0f;
				b32 isNotTooFar = depth <= 1.0f;
				b32 isLessFarThanPrevious = globalState.depthBuffer[pixelId] > depth;
				if (isNotTooNear && isNotTooFar && isLessFarThanPrevious)
				{
					v3 finalColor = {};

#if 1
					if (T0 > 0.005 && T1 > 0.005 && T2 > 0.005) 
					{
						finalColor = T0 * color0 + T1 * color1 + T2 * color2;
						finalColor = finalColor * (255);
					}
					else
					{
						finalColor = V3(0, 0, 0);
					}
#else
					finalColor = T0 * color0 + T1 * color1 + T2 * color2;
					finalColor = finalColor * (255);					
#endif

					// 0xAARRGGBB
					globalState.frameBufferPixels[pixelId] = getColor(finalColor);
					globalState.depthBuffer[pixelId] = depth;
				}
			}
		}
	}
}

// обробник повідомлень вікна, що використовує обробник за замовчуванням
LRESULT Win32WindowCallback(HWND windowHangle, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT result = {};

	switch (message)
	{
		case WM_DESTROY:
		case WM_CLOSE:
		{
			// якщо вікно має бути закрите, то ми маємо зупинити програму
			globalState.isRunning = false;
		} break;
		default:
		{	
			// якщо ми не оброблюємо повідомлення, його оброблює функція за замовчуванням
			result = DefWindowProcA(windowHangle, message, wParam, lParam);
		}
	}
	
	return result;
}

int WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline,  int cmdshow)
{
	globalState.isRunning = true;
	LARGE_INTEGER timerFrequency = {};
	Assert(QueryPerformanceFrequency(&timerFrequency));

	{ // create window
		// register new window template with name "Graphics Tutorial"
		WNDCLASSA windowClass = {};
		windowClass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
		windowClass.lpfnWndProc = Win32WindowCallback;
		windowClass.cbClsExtra = 0;
		windowClass.cbWndExtra = 0;
		windowClass.hInstance = hInst;
		windowClass.hIcon = NULL;
		windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
		windowClass.hbrBackground = NULL;
		windowClass.lpszMenuName = NULL;
		windowClass.lpszClassName = "Graphics Tutorial";
		if (!RegisterClassA(&windowClass))
		{
			InvalidCodePath;
		}

		// creating new window in OS with name "Graphics Tutorial"
		globalState.windowHandle = CreateWindowExA(
			NULL,
			windowClass.lpszClassName,
			"Graphics Tutorial",
			WS_OVERLAPPEDWINDOW | WS_VISIBLE,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			1280,
			720,
			NULL,
			NULL,
			hInst,
			NULL
		);
		if (!globalState.windowHandle)
		{
			InvalidCodePath;
		}

		globalState.deviceContext = GetDC(globalState.windowHandle);
	}

	{ // create frame buffer
		RECT clientRect = {};
		Assert(GetClientRect(globalState.windowHandle, &clientRect));
		globalState.frameBufferWidth = clientRect.right;
		globalState.frameBufferHeight = clientRect.bottom;
		globalState.frameBufferPixels = (u32*) malloc(sizeof(u32) * globalState.frameBufferWidth * globalState.frameBufferHeight);
		globalState.depthBuffer = (f32*) malloc(sizeof(f32) * globalState.frameBufferWidth * globalState.frameBufferHeight);
	}

	{ // MAIN LOOP
		LARGE_INTEGER beginTime = {};
		LARGE_INTEGER endTime = {};
		Assert(QueryPerformanceCounter(&beginTime));

		while (globalState.isRunning)
		{
			Assert(QueryPerformanceCounter(&endTime));
			f32 frameTime = f32(endTime.QuadPart - beginTime.QuadPart) / f32(timerFrequency.QuadPart);
			beginTime = endTime;

			RECT clientRect = {};
			Assert(GetClientRect(globalState.windowHandle, &clientRect));
			u32 clientWidth = clientRect.right - clientRect.left;
			u32 clientHeight = clientRect.bottom - clientRect.top;
			f32 aspectRatio = f32(clientWidth) / f32(clientHeight);
			f32 fov = 70;
			f32 nearView = 0.1f;
			f32 farView = 1000.0f;

			// second message 
			MSG message = {};
			while (PeekMessageA(&message, globalState.windowHandle, 0, 0, PM_REMOVE))
			{
				InputState* inputState = &globalState.inputState;
				switch (message.message)
				{
					case WM_KEYDOWN:
					case WM_KEYUP:
					{
						bool isDown = !(message.lParam >> 31);

						if (message.wParam == 'W')
						{
							inputState->wDown = isDown;
						}

						if (message.wParam == 'S') 
						{
							inputState->sDown = isDown;
						}

						if (message.wParam == 'A')
						{
							inputState->aDown = isDown;
						}

						if (message.wParam == 'D') 
						{
							inputState->dDown = isDown;
						}

						if (message.wParam == VK_SPACE) 
						{
							inputState->spaceDown = isDown;
						}

						if (message.wParam == VK_CONTROL) 
						{
							inputState->ctrlDown = isDown;
						}
					} break;
					case WM_LBUTTONDOWN:
					{
						inputState->mouseDown = true;
					} break;
					case WM_LBUTTONUP:
					{
						inputState->mouseDown = false;
					} break;
					case WM_QUIT:
					{
						globalState.isRunning = false;
					} break;
					default:
					{
						TranslateMessage(&message);
						DispatchMessage(&message);
					}
				}
			}

			// fill frame buffer
			for (u32 y = 0; y < globalState.frameBufferHeight; y++)
			{
				for (u32 x = 0; x < globalState.frameBufferWidth; x++)
				{
					u32 pixelId = y * globalState.frameBufferWidth + x;

					u8 red	 = 0;
					u8 green = 0;
					u8 blue	 = 0;
					u8 alpha = 255;
					u32 pixelColor = (u32) alpha << 24| (u32) red << 16 | (u32) green << 8  | (u32) blue;

					globalState.frameBufferPixels[pixelId] = pixelColor;
					globalState.depthBuffer[pixelId] = FLT_MAX;
				}
			}

			// NOTE: Calculate camera translation impact
			m4 cameraTransform = identityM4();
			{
				InputState* inputState = &globalState.inputState;
				CameraState* cameraState = &globalState.cameraState;
			
				// mouse
				m4 cameraAxisTransform;
				{
					v2 currentMousePos = {};
					{
						POINT windowsCursorPos = {};
						
						Assert(GetCursorPos(&windowsCursorPos));
						Assert(ScreenToClient(globalState.windowHandle, &windowsCursorPos));
						windowsCursorPos.y = clientRect.bottom - windowsCursorPos.y; 
						currentMousePos.x = (f32)windowsCursorPos.x / clientRect.right;
						currentMousePos.y = (f32)windowsCursorPos.y / clientRect.bottom;
					}

					if (inputState->mouseDown)
					{
						if (!inputState->mouseWasDown)
						{
							inputState->lastMousePos = currentMousePos;
						}
					
						v2 delta = currentMousePos - inputState->lastMousePos;
						cameraState->yaw += delta.x;
						cameraState->pitch += delta.y;

						inputState->lastMousePos = currentMousePos;
					}
					inputState->mouseWasDown = inputState->mouseDown;

					m4 yawTransform = rotationMatrix(0, cameraState->yaw, 0);
					m4 pitchTransform = rotationMatrix(cameraState->pitch, 0, 0);
					cameraAxisTransform = yawTransform * pitchTransform;
				}

				// keyboard
				v3 up = normalize((cameraAxisTransform * V4(0, 1, 0, 0)).xyz);
				v3 right = normalize((cameraAxisTransform * V4(1, 0, 0, 0)).xyz);
				v3 lookAt = normalize((cameraAxisTransform * V4(0, 0, 1, 0)).xyz);
				
				m4 cameraViewTransform = identityM4();
				cameraViewTransform.v[0].x = right.x;
				cameraViewTransform.v[1].x = right.y;
				cameraViewTransform.v[2].x = right.z;

				cameraViewTransform.v[0].y = up.x;
				cameraViewTransform.v[1].y = up.y;
				cameraViewTransform.v[2].y = up.z;

				cameraViewTransform.v[0].z = lookAt.x;
				cameraViewTransform.v[1].z = lookAt.y;
				cameraViewTransform.v[2].z = lookAt.z;

				if (inputState->wDown)
				{
					cameraState->pos += lookAt * frameTime;
				}
				if (inputState->sDown)
				{
					cameraState->pos -= lookAt * frameTime;
				}
				if (inputState->dDown)
				{
					cameraState->pos += right * frameTime;
				}
				if (inputState->aDown)
				{
					cameraState->pos -= right * frameTime;
				}
				if (inputState->spaceDown)
				{
					cameraState->pos += up * frameTime;
				}
				if (inputState->ctrlDown)
				{
					cameraState->pos -= up * frameTime;
				}

				cameraTransform = cameraViewTransform * translationMatrix(-cameraState->pos);
			}

			// Draw Driangle
			const f32 t = 0.25f * (1.0f + sqrtf(5.0f));
			const f32 s = 0.5f;

			v3 modelVertices[] = 
			{
				V3(-s,  t,  0.0f), // 1
				V3( s,  t,  0.0f), // 2
				V3(-s, -t,  0.0f), // 3
				V3( s, -t,  0.0f), // 4

				V3( 0.0f, -s,  t), // 5
				V3( 0.0f,  s,  t), // 6
				V3( 0.0f, -s, -t), // 7
				V3( 0.0f,  s, -t), // 8

				V3( t,  0.0f, -s), // 9
				V3( t,  0.0f,  s), // 10
				V3(-t,  0.0f, -s), // 11
				V3(-t,  0.0f,  s), // 12
			};

			v3 modelColors[ArrayCount(modelVertices)];
			for (u32 i = 0; i < ArrayCount(modelVertices); ++i)
			{
				modelColors[i] = V3(
					0.55f + 0.45f * modelVertices[i].x,
					0.55f + 0.45f * modelVertices[i].y,
					0.55f + 0.45f * modelVertices[i].z
				);
			}

			u32 modelIndices[] = 
			{
				1, 12,  6,
				1,  6,  2,
				1,  2,  8,
				1,  8, 11,
				1, 11, 12,

				2,  6, 10,
				6, 12,  5,
				12, 11,  3,
				11,  8,  7,
				8,  2,  9,

				4, 10,  5,
				4,  5,  3,
				4,  3,  7,
				4,  7,  9,
				4,  9, 10,

				5, 10,  6,
				3,  5, 12,
				7,  3, 11,
				9,  7,  8,
				10,  9,  2,
			};

			f32 r = globalState.currentAngle;
			m4 transformation = perspectiveMatrix(fov, aspectRatio, nearView, farView) 
							  * cameraTransform 
							  * translationMatrix(0, 0, 2.0f);

			for (u32 i = 0; i < ArrayCount(modelIndices); i += 3)
			{
				u32 index0 = modelIndices[i] - 1;
				u32 index1 = modelIndices[i + 1] - 1;
				u32 index2 = modelIndices[i + 2] - 1;
				drawTriangle(
					modelVertices[index0], modelVertices[index1], modelVertices[index2],
					modelColors[index0], modelColors[index1], modelColors[index2],
					transformation
				);
			}

			globalState.currentAngle += frameTime * 0.4;
			if (globalState.currentAngle >= 2.0f * std::numbers::pi)
			{
				globalState.currentAngle -= 2.0f * std::numbers::pi;
			}

			{ // draw from buffer
				BITMAPINFO bitmapInfo = {};
				bitmapInfo.bmiHeader.biSize = sizeof(tagBITMAPINFOHEADER);
				bitmapInfo.bmiHeader.biWidth = globalState.frameBufferWidth;
				bitmapInfo.bmiHeader.biHeight = globalState.frameBufferHeight;
				bitmapInfo.bmiHeader.biPlanes = 1;
				bitmapInfo.bmiHeader.biBitCount = 32;
				bitmapInfo.bmiHeader.biCompression = BI_RGB;

				bool copyResult = StretchDIBits(
					globalState.deviceContext,
					0,
					0,
					clientWidth,
					clientHeight,
					0,
					0,
					globalState.frameBufferWidth,
					globalState.frameBufferHeight,
					globalState.frameBufferPixels,
					&bitmapInfo,
					DIB_RGB_COLORS,
					SRCCOPY
				);
				Assert(copyResult);
			}
		}
	}

	return 0;
}