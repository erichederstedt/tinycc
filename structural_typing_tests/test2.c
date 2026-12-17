struct Struct1 {
	int x;
};

int main(void) {
	struct Struct1 struct1 = {0};
	struct1.x = 1;
	struct { int x; } struct2 = {0};
	struct2 = struct1;
}
