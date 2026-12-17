// Should fail to compile

struct Struct1 {
	int x;
};

int main(void) {
	struct Struct1 struct1 = {0};
	struct { float x; } struct2 = struct1;
}
