struct Struct1 {
	int x;
};

int main(void) {
	struct Struct1 struct1 = {0};
	struct { int x; } struct2 = struct1;
}
