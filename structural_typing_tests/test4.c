struct Struct2 {
	int x;
};

int main(void) {
	struct { int x; } struct1 = {0};
	struct1.x = 1;
	struct Struct2 struct2 = {0};
	struct2 = struct1;
}
