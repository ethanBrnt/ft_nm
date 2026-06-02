#!/bin/sh

test() {
	echo -e "\n\n--- TEST: ./ft_nm $1---"
	./ft_nm $1 > ./tests/out_ft_nm
	echo $? > ./tests/ret_val_ft_nm
	nm $1 > ./tests/out_nm
	echo $? > ./tests/ret_val_nm
	diff ./tests/out_ft_nm ./tests/out_nm -s
	diff ./tests/ret_val_ft_nm ./tests/ret_val_nm -s
}

test;
test main.o;
test ft_nm;
test ./tests/test32;
test ./tests/test.so;
test wrongfile;
test "wrongfile ./tests/test32";
test "ft_nm ./tests/test32 main.o";
test "-g ./tests/test32";
test "-r ./tests/test32";
test "-u ./tests/test32";
test "-p ./tests/test32";
test "-d ./tests/test32";
test "-g -r ./tests/test32";
test "-g -u -r ./tests/test32";
test "-g -u -p ./tests/test32";
test "-u -p ./tests/test32";
test "-u -p -r ./tests/test32";
test "-u";
test "-r";
