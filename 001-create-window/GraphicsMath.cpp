#include <cmath>
#include <numbers>

#include "GraphicsMath.hpp"

using std::cos;
using std::sin;
using std::tan;

//
// NOTE: V2
//

v2 V2(f32 arg)
{
	v2 result = {};
	result.x = arg;
	result.y = arg;
	return result;
}

v2 V2(f32 x, f32 y)
{
	v2 result = {};
	result.x = x;
	result.y = y;
	return result;
}

v2 operator+(v2 a, v2 b)
{
	v2 result = {};
	result.x = a.x + b.x;
	result.y = a.y + b.y;
	return result;
}

v2 operator-(v2 a, v2 b)
{
	v2 result = {};
	result.x = a.x - b.x;
	result.y = a.y - b.y;
	return result;
}

v2 operator*(v2 a, v2 b)
{
	v2 result = {};
	result.x = a.x * b.x;
	result.y = a.y * b.y;
	return result;
}

v2 operator*(f32 a, v2 b)
{
	v2 result = {};
	result.x = a * b.x;
	result.y = a * b.y;
	return result;
}

v2 operator/(v2 a, f32 b)
{
	v2 result = {};
	result.x = a.x / b;
	result.y = a.y / b;
	return result;
}

//
// NOTE: v3
//

v3 V3(f32 arg)
{
	v3 result = {};
	result.x = arg;
	result.y = arg;
	result.z = arg;
	return result;
}

v3 V3(f32 x, f32 y, f32 z)
{
	v3 result = {};
	result.x = x;
	result.y = y;
	result.z = z;
	return result;
}

v3 operator+(v3 a, v3 b)
{
	v3 result = {};
	result.x = a.x + b.x;
	result.y = a.y + b.y;
	result.z = a.z + b.z;
	return result;
}

v3 operator-(v3 a, v3 b)
{
	v3 result = {};
	result.x = a.x - b.x;
	result.y = a.y - b.y;
	result.z = a.z - b.z;
	return result;
}

v3 operator*(f32 a, v3 v)
{
	v3 result = {};
	result.x = v.x * a;
	result.y = v.y * a;
	result.z = v.z * a;
	return result;
}

v3 operator*(v3 v, f32 a)
{
	return a * v;
}

v3 operator/(v3 v, f32 a)
{
	v3 result = {};
	result.x = v.x / a;
	result.y = v.y / a;
	result.z = v.z / a;
	return result;
}

u32 getColor(v3 rgb)
{
	u32 color = 0xFF << 24;
	color += (u32) rgb.r << 16;
	color += (u32) rgb.g << 8;
	color += (u32) rgb.b;
	return color; 
}

v3 operator+=(v3& a, v3 b)
{
	a = a + b;
	return a;
}

v3 operator-=(v3& a, v3 b)
{
	a = a - b;
	return a;
}

v3 operator/=(v3& a, f32 scalar)
{
	a.x = a.x / scalar;
	a.y = a.y / scalar;
	a.z = a.z / scalar;
	return a;
}

v3 operator-(v3 a)
{
	v3 result = {};
	result.x = -a.x;
	result.y = -a.y;
	result.z = -a.z;
	return result;
}

v3 normalize(v3 a)
{
	f32 length = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
	v3 result = a / length;
	return result;
}

//
// NOTE: v4
//

v4 V4(f32 x, f32 y, f32 z, f32 w)
{
	v4 result = {};
	result.x = x;
	result.y = y;
	result.z = z;
	result.w = w;
	return result;
}

v4 V4(v3 a, f32 w)
{
	v4 result = {};
	result.xyz = a;
	result.w = w;
	return result;
}

v4 operator*(v4 vec, f32 a)
{
	v4 result = {};
	result.x = vec.x * a;
	result.y = vec.y * a;
	result.z = vec.z * a;
	result.w = vec.w * a;
	return result;
}

v4 operator+(v4 a, v4 b)
{
	v4 result = {};
	result.x = a.x + b.x;
	result.y = a.y + b.y;
	result.z = a.z + b.z;
	result.w = a.w + b.w;
	return result;
}


//
// NOTE: m4
//

m4 identityM4()
{
	m4 result = {};
	result.v[0].x = 1.0f;
	result.v[1].y = 1.0f;
	result.v[2].z = 1.0f;
	result.v[3].w = 1.0f;
	return result;
}

m4 scaleMatrix(f32 x, f32 y, f32 z)
{
	m4 result = identityM4();
	result.v[0].x = x;
	result.v[1].y = y;
	result.v[2].z = z;
	return result;
}

m4 translationMatrix(f32 x, f32 y, f32 z)
{
	m4 result = identityM4();
	result.v[3].x = x;
	result.v[3].y = y;
	result.v[3].z = z;
	return result;
}

m4 translationMatrix(v3 xyz)
{
	return translationMatrix(xyz.x, xyz.y, xyz.z);
}

m4 rotationMatrix(f32 x, f32 y, f32 z)
{
	m4 xAxisMatrix = identityM4();
	xAxisMatrix.v[1].y = cos(x);
	xAxisMatrix.v[1].z = sin(x);
	xAxisMatrix.v[2].y = -sin(x);
	xAxisMatrix.v[2].z = cos(x);

	m4 yAxisMatrix = identityM4();
	yAxisMatrix.v[0].x = cos(y);
	yAxisMatrix.v[0].z = sin(y);
	yAxisMatrix.v[2].x = -sin(y);
	yAxisMatrix.v[2].z = cos(y);

	m4 zAxisMatrix = identityM4();
	zAxisMatrix.v[0].x = cos(z);
	zAxisMatrix.v[0].y = sin(z);
	zAxisMatrix.v[1].x = -sin(z);
	zAxisMatrix.v[1].y = cos(z);

	return zAxisMatrix * yAxisMatrix * xAxisMatrix;
}

v4 operator*(m4 matrix, v4 vec)
{
	v4 result = matrix.v[0] * vec.x 
				+ matrix.v[1] * vec.y 
				+ matrix.v[2] * vec.z 
				+ matrix.v[3] * vec.w;
	return result;
}

m4 operator*(m4 a, m4 b)
{
	m4 result = {};
	result.v[0] = a * b.v[0];
	result.v[1] = a * b.v[1];
	result.v[2] = a * b.v[2];
	result.v[3] = a * b.v[3];
	return result;
}

m4 perspectiveMatrix(f32 fov, f32 aspectRatio, f32 nearZ, f32 farZ)
{
	m4 result = {};
	f32 fovRadians = (std::numbers::pi / 180.0) * fov;
	result.v[0].x = 1.0f / (aspectRatio * tan(fovRadians * 0.5f));
	result.v[1].y = 1.0f / (tan(fovRadians * 0.5f));
	result.v[2].z = -(farZ / (nearZ - farZ));
	result.v[3].z = (nearZ * farZ) / (nearZ - farZ);
	result.v[2].w = 1;
	
	return result;
}