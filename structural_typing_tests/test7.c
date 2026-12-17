// Should fail to compile

struct Struct1 {
	int x;
};

struct Struct2 {
	int x;
};

int main(void) {
	struct Struct1 struct1 = {0};
	struct Struct2 struct2 = struct1;
}
