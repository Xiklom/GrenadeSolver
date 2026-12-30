#include <iostream>
#include <cmath>
#include <fstream>
#include <cstdint>
#include <cstring>
#include <string>
#include "json.hpp"
#include <vector>

using json = nlohmann::json;


struct Vector3 {
	double x;
	double y;
	double z;
};

struct GrenadeState {
	Vector3 position;
	Vector3 velocity;

};

struct MapHeader {
	char Magic[8];
	uint32_t Version;
	uint32_t Reserved;
	uint64_t JSON_size;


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

void simulateStep(GrenadeState& state, double dt, double gravity){
	Vector3 a{0,0,-gravity};
	Vector3 rnew = state.position + state.velocity * dt + a * (dt * dt / 2);
	Vector3 vnew = state.velocity + a * dt;
	state.position=rnew;
	state.velocity = vnew;
}

bool loadMapMetadata(const char* path_to_file, MapHeader& header, std::string& json) {
	std::ifstream file(path_to_file, std::ios::binary);
	if (!file.is_open()) {
		return false;

	}
	file.read(header.Magic, 8);
	file.read(reinterpret_cast<char*>(&header.Version), sizeof(header.Version));
	file.read(reinterpret_cast<char*>(&header.Reserved), sizeof(header.Reserved));
	file.read(reinterpret_cast<char*>(&header.JSON_size), sizeof(header.JSON_size));

	if (file.fail()) {
		return false;

	}

	file.seekg(0, std::ios::end);
	std::streamoff file_size = file.tellg();

	if (file_size < 24) {
		return false;
	}

	if (!(std::memcmp(header.Magic, "S2GEOM\0", 8) == 0
		&& header.Version == 1 
		&& header.Reserved ==0 
		&& header.JSON_size >0 
		&& header.JSON_size <= static_cast<uint64_t>(file_size - 24))) {
		return false;
	}

	file.seekg(24, std::ios::beg);
	json.resize(header.JSON_size);
	file.read(json.data(), header.JSON_size);

	if (file.fail()) {
		return false;

	}
	return true;

}




int main() {
	MapHeader header{};
	std::string json;
	bool test = loadMapMetadata("C:\\Users\\Asus\\Desktop\\GrenadeSolver\\GrenadeSolver_MapGeometry_v1\\geometry\\geometry.s2g", header, json);
	std::cout << "geometry.s2g is loaded: " << std::boolalpha << test << "\n";
	if (test) {
		nlohmann::json metadata = nlohmann::json::parse(json);
		std::cout << metadata["format"] << "\n";
		std::cout << metadata["units"] << "\n";
		std::cout << metadata["resources"].size() << "\n";
		std::cout << metadata["resources"][0]["path"] << "\n";
		std::cout << header.Version << "\n";
		std::cout << header.JSON_size << "\n";
		std::cout<<json.substr(0, 1000)<<"\n";
	}

}