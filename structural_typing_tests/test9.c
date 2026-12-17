// Should return 5
#define Arr(type, size) struct { type data[(size)]; int length; }
#define arr_push(arr, value) ((arr).data[(arr).length++] = (value))

int main(void) {
	Arr(int, 5) my_array = {0};
	arr_push(my_array, 5);
	return my_array.data[0];
}
