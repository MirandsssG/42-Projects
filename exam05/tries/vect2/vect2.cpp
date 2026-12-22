#include "vect2.hpp"

vect2::vect2() {
	v[0] = 0;
	v[1] = 0;
}
vect2::vect2(int x, int y) {
	v[0] = x;
	v[1] = y;
}
vect2::vect2(const vect2 &other) {
	v[0] = other.v[0];
	v[1] = other.v[1];
}
vect2::~vect2() {

}
vect2 &vect2::operator=(const vect2 &other) {
	if (this != &other)
	{
		v[0] = other.v[0];
		v[1] = other.v[1];
	}
	return (*this);
}
int &vect2::operator[](int n) {
	return (v[n]);
}
const int &vect2::operator[](int n) const {
	return (v[n]);
}
vect2 vect2::operator+(const vect2 &other) const {
	return vect2(v[0] + other.v[0], v[1] + other.v[1]);
}
vect2 vect2::operator-(const vect2 &other) const {
	return vect2(v[0] - other.v[0], v[1] - other.v[1]);
}
vect2 vect2::operator-() const {
	return vect2(-v[0], -v[1]);
}
vect2 vect2::operator*(int n) const {
	return vect2(v[0] * n, v[1] * n);
}
vect2 &vect2::operator+=(const vect2 &other) {
	v[0] += other.v[0];
	v[1] += other.v[1];
	return (*this);
}
vect2 &vect2::operator-=(const vect2 &other) {
	v[0] -= other.v[0];
	v[1] -= other.v[1];
	return (*this);
}
vect2 &vect2::operator*=(int n) {
	v[0] *= n;
	v[1] *= n;
	return (*this);
}
vect2 &vect2::operator++() {
	++v[0];
	++v[1];
	return *this;
}
vect2 &vect2::operator--() {
	--v[0];
	--v[1];
	return *this;
}
vect2 vect2::operator++(int) {
	vect2 temp(*this);
	++(*this);
	return (temp);
}
vect2 vect2::operator--(int) {
	vect2 temp(*this);
	--(*this);
	return (temp);
}
bool vect2::operator==(const vect2 &other) const {
	return (v[0] == other.v[0] && v[1] == other.v[1]);
}
bool vect2::operator!=(const vect2 &other) const {
	return !(*this == other);
}
vect2 operator*(int n, const vect2 &v) {
	return (v * n);
}
std::ostream &operator<<(std::ostream &out, const vect2 &v) {
	out << "{" << v[0] << ", " << v[1] << "}";
	return out;
}
