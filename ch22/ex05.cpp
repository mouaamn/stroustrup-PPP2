/*
Fortran:
	program helloworld
	  ! This is a comment
	  print *, 'hello, world'
	end program helloworld

COBOL:
	IDENTIFICATION DIVISION.
	PROGRAM-ID. helloworld.
	PROCEDURE DIVISION.
	DISPLAY 'hello, world'.
	STOP RUN.

LISP (Common LISP):
	(format t "hello, world")

ALGOL (68):
	begin
	  print(("hello, world", newline))
	end

PASCAL:
	program helloworld;
	begin
	  WriteLn('hello, world');
	end.

Ada:
	With Ada.Text_IO;
	procedure helloworld is
	  use Ada.Text_IO;
	begin
	  Put_line ("hello, world");
	end helloworld;

Simula:
	Begin
	  OutText ("hello, world");
	  Outimage;
	End;

C:
	#include <stdio.h>
	int main() {
	  printf("hello, world");
	}

C++:
	#include <iostream>
	int main () {
	  std::cout << "hello, world";
	}
*/