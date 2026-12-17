struct Struct2 {
	int x;
};

int main(void) {
	struct { int x; } struct1 = {0};
	struct Struct2 struct2 = struct1;
}
