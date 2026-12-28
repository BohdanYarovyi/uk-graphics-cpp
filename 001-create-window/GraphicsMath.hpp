#pragma once

#include "Win32Graphics.hpp"

union v2
{
	struct
	{
		f32 x;
		f32 y;
	};

	f32 e[2];
};

union v3
{
	struct
	{
		f32 x;
		f32 y;
		f32 z;
	};

	struct
	{
		f32 r;
		f32 g;
		f32 b;
	};

	struct
	{
		v2 xy;
		f32 ignored0;
	};

	struct
	{
		f32 ignored0;
		v2 yz;
	};

	f32 e[3];
};

union v4
{
	struct
	{
		f32 x;
		f32 y;
		f32 z;
		f32 w;
	};

	struct
	{
		f32 r;
		f32 g;
		f32 b;
		f32 a;
	};

	struct
	{
		v3 xyz;
		f32 ignored0;
	};

	struct
	{  
		v2 xy;
		v2 ignored1;
	};

	f32 e[4];
};

union m4
{
	v4 v[4];
	f32 e[16];
};

//
// NOTE: v2
//

v2 V2(f32 arg);

v2 V2(f32 x, f32 y);

v2 operator+(v2 a, v2 b);

v2 operator-(v2 a, v2 b);

v2 operator*(v2 a, v2 b);

v2 operator*(f32 a, v2 b);

v2 operator/(v2 a, f32 b);

//
// NOTE: v3
//

v3 V3(f32 arg);

v3 V3(f32 x, f32 y, f32 z);

v3 operator+(v3 a, v3 b);

v3 operator-(v3 a, v3 b);

v3 operator*(f32 a, v3 v);

v3 operator*(v3 v, f32 a);

v3 operator/(v3 v, f32 a);

u32 getColor(v3 rgb);

v3 operator+=(v3& a, v3 b);

v3 operator-=(v3& a, v3 b);

v3 operator/=(v3& a, f32 scalar);

v3 operator-(v3 a);

v3 normalize(v3 a);

//
// NOTE: v4
//


v4 V4(f32 x, f32 y, f32 z, f32 w);

v4 V4(v3 a, f32 w);

v4 operator*(v4 vec, f32 a);

v4 operator+(v4 a, v4 b);


//
// NOTE: m4
//

m4 identityM4();

m4 scaleMatrix(f32 x, f32 y, f32 z);

m4 translationMatrix(f32 x, f32 y, f32 z);

m4 translationMatrix(v3 xyz);

m4 rotationMatrix(f32 x, f32 y, f32 z);

v4 operator*(m4 m, v4 v);

m4 operator*(m4 a, m4 b);

m4 perspectiveMatrix(f32 fov, f32 aspectRatio, f32 nearZ, f32 farZ);