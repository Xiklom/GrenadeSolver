#include <iostream>
#include <cmath>

struct Vector3 {
	double x;
	double y;
	double z;
};

Vector3 operator+(const Vector3& a,const Vector3& b) {
	double resultx = a.x + b.x;
	double resulty = a.y + b.y;
	double resultz = a.z + b.z;
	return { resultx, resulty, resultz };
}

Vector3 operator-(const Vector3& a, const Vector3& b) {
	double resultx = a.x - b.x;
	double resulty = a.y - b.y;
	double resultz = a.z - b.z;
	return { resultx, resulty, resultz };
}

Vector3 operator*(const Vector3& a, double scalar) {
	double resultx = a.x * scalar;
	double resulty = a.y * scalar;
	double resultz = a.z * scalar;
	return { resultx, resulty, resultz };
}

double length(const Vector3& a) {
	double vector_lenght = sqrt(a.x *a.x + a.y * a.y + a.z * a.z);
	return vector_lenght;
}

Vector3 normalize(const Vector3& a) {
	double len = length(a);
	if (len > 1e-12) {
		return { a * (1 / len) };
	}
	return { 0,0,0 };
	/*double normx = a.x / len;
	double normy = a.y / len;
	double normz = a.z / len;
	return { normx,normy,normz };*/
}

double dot(const Vector3& a, const Vector3& b) {
	double dot_product = (a.x * b.x + a.y * b.y + a.z * b.z);
	return dot_product;
}


Vector3 reflect(const Vector3& v, const Vector3& n, double e) {
	double vn = dot(v, n);
	if (vn >= 0) {
		return v;
	}
	return v - n*((1+e )*vn);
}

int main() {
	Vector3 position{ 100,200,50 };
	Vector3 velocity{ 300,150,400 };
	double scalar = 0.1;
	Vector3 sum = position+ velocity;
	Vector3 diff = position- velocity;
	Vector3 prod = position* scalar;
	Vector3 rnew =position+ velocity* scalar;
	Vector3 test1{ 3,4,0 };
	Vector3 test2{ 0,0,0 };
	Vector3 test3{ -3,-4,0 };
	Vector3 test4{ 1,2,2 };

	double test_len = length(test1);

	Vector3 test_norm1 = normalize(test1);
	Vector3 test_norm2 = normalize(test2);
	Vector3 test_norm3 = normalize(test3);
	Vector3 test_norm4 = normalize(test4);

	Vector3 test5{ 1,2,3 };
	Vector3 test6{ 1,0,0 };
	Vector3 test7{ 1,0,0 };
	Vector3 test8{ 3,4,0 };

	Vector3 test9{ 4,5,6 };
	Vector3 test10{ 0,1,0 };
	Vector3 test11{ -1,0,0 };
	Vector3 test12{ 3,4,0 };

	double test_dot5 = dot(test5,test9);
	double test_dot6 = dot(test6, test10);
	double test_dot7 = dot(test7, test11);
	double test_dot8 = dot(test8, test12);



	std::cout << "Grenade Solver v0.1\n";
	std::cout << "Initialization successful\n";
	std::cout << "Position:" << " "<< "(" << position.x << "," << position.y << "," << position.z << ")\n";
	std::cout << "Velocity:" << " " << "(" << velocity.x << "," << velocity.y << "," << velocity.z << ")\n";
	std::cout << "Addition:" << " " << "(" << sum.x << "," << sum.y << "," << sum.z << ")\n";
	std::cout << "Subtraction:" << " " << "(" << diff.x << "," << diff.y << "," << diff.z << ")\n";
	std::cout << "Multiplication:" << " " << "(" << prod.x << "," << prod.y << "," << prod.z << ")\n";
	std::cout << "newposition:" << " " << "(" << rnew.x << "," << rnew.y << "," << rnew.z << ")\n";
	std::cout << test_len<<"\n";
	std::cout << "(" << test_norm1.x << "," << test_norm1.y << "," << test_norm1.z << ")\n";
	std::cout << "(" << test_norm2.x << "," << test_norm2.y << "," << test_norm2.z << ")\n";
	std::cout << "(" << test_norm3.x << "," << test_norm3.y << "," << test_norm3.z << ")\n";
	std::cout << "(" << test_norm4.x << "," << test_norm4.y << "," << test_norm4.z << ")\n";
	std::cout <<test_dot5<<"\n";
	std::cout << test_dot6 << "\n";
	std::cout << test_dot7 << "\n";
	std::cout << test_dot8 << "\n";
}