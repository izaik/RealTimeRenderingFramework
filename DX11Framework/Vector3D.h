#pragma once
#include <cmath>

struct Vector3D {
	float x;
	float y;
	float z;
};

float Magnitude(Vector3D a) {
	float xSq = a.x * a.x;
	float ySq = a.y * a.y;
	float zSq = a.z * a.z;

	float sum = xSq + ySq + zSq;
	float sqRoot = sqrt(sum);

	return sqRoot;
}

Vector3D Normalise(Vector3D a) {
	float mag = Magnitude(a);

	float xNormal = a.x / mag;
	float yNormal = a.y / mag;
	float zNormal = a.z / mag;

	Vector3D vec = Vector3D{ xNormal, yNormal, zNormal };
	return vec;
}

float Dot(Vector3D a, Vector3D b) {
	float x = a.x * b.x;
	float y = a.y * b.y;
	float z = a.z * b.z;

	return x + y + z;
}

float Angle(Vector3D a, Vector3D b) {
	float dotProduct = Dot(a, b);

	float magA = Magnitude(a);
	float magB = Magnitude(b);

	float final = acos(dotProduct / (magA * magB)); //acos returns radians

	return final;
}

Vector3D Cross(Vector3D a, Vector3D b) {
	float crossX = a.y * b.z - a.z * b.y;
	float crossY = a.z * b.x - a.x * b.z;
	float crossZ = a.x * b.y - a.y * b.x;

	Vector3D vec = Vector3D{ crossX, crossY, crossZ };
	return vec;
}