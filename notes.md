## Objects, types, and values

An _Object_ is a region in memory with a type.  
A named object is called a _variable._  
An object’s type specifies what value can be stored in the object, and what operations can be done on the value.

A _whitespace_ is a space, a newline, or a tab.

A program is _type-safe_ when it uses types according to their rules.  
_Narrowing conversions_ happen when values, when converted, they lose data (e.g., float to int).

We prefer _universal and uniform initialization `{}`,_ but we use `=` out of habit.  
Tho, with `auto` we tend to use `=`, because there is no potential narrowing conversion.

## Computation

_Computation_ is taking input(s) and giving output(s) based on the input(s).

> All that a program ever does is to compute.

When we say “input/output” we usually mean input/output to/from a program, but it could be to/from parts of a program (functions).

Inputs to parts of a program are called _arguments._  
Outputs from parts of a program are called _results._

Our job as programmers is to compute, _correctly,_ _simply,_ and _efficiently._  
The way to organize a program is to break up big computations into many little ones. This can be done by _abstractions,_ and _divide and conquer._

> We humans, can't deal with big problems unless we break them into many little ones.

An _expression_ computes a value from a set of operands using operators.  
A _constant expression_ is an expression, but the operands are constants.  
The simplest expressions include: `1`, `'a'`, `"Asian women"`, `3.14`.

A _statement_ is an instruction to a computer.  
Statements include: expressions, declarations, if-statements, for-statements, while-statements, etc.  
An _empty statement_ is a statement that doesn't have a body. An example includes: `while(...);`.

There's no such thing as “else-if-statements” in C++. The form goes:

    if (expression) statement else statement

in else's statement you can put another if-statement.

The value we switch must be a `char`, `int`, or `enumeration`.  
The case label values must be constants.

Doing something several times is called _repetition_ or — iteration when you go through a set of elements.

while-statements poorly manage their _loop/control variable._

A _compound-statement/block_ is a sequence of statements delimited by curly-braces.  
A _vector_ is a sequence of elements accessed by an index.

A _function_ is a named sequence of statements.  
If a computation is worthy of a name, it should be a function.  
Every function should do a single logical action.  
Functions should reflect the structure of a program, and describe the logically separate parts.

range-for-statements are only used to iterate over a sequence in order. For more sophisticated iterations use for-statements.

## Errors

Compile-time errors:

- Syntax errors: not well formed to language grammar.
- Type errors: mismatch between variables, and assigned values (arguments, initializers, etc.).

Link-time errors: ODR, missing definitions, etc.

Run-time errors: errors found by a running program; that running program could be an OS, library or usercode.

~~Logic errors: Asian women~~.

The callee should detect and report run-time errors, unless there's a reason not to. Such as if the definition is inaccessible.

After detecting a run-time error, how should you report it? You could return an error code (that's what Win32 does), but that has its downfalls. Such as what if you can't find a value that indicates an error code, that now both the callee and the caller need to check, or what if the caller forgets to check? Instead, C++ provides a mechanism for handling errors, called _exceptions._ The callee throws an exception and a direct or indirect caller catches the exception if interested.

If you try to index an element out of range, the standard container will throw an exception of type std::out_of_range. This error is so famous that it has several names: _off-by_one error,_ _range error,_ and _bounds error._ 

std::runtime_error, and std::out_of_range derive from std::exception.

Narrowing is a logical error. To prevent it, we implement `narrow_cast<type>(value)` which throws an exception if narrowing happens or returns the casted value otherwise. Or simply use `{}`.

_Debugging_ is the process of finding and removing bugs. It goes like this:

1. Get the program to compile
2. Get the program to link
3. Get the program to do what it's supposed to do

and repeat until the program is free of errors, or errors we consider unacceptable for it.

The term “bug” is claimed to be originated from old computers where bugs used to enter and ruin their electronics.

> The last bug is a programmers' joke: there's no such creature.

For pre/post conditions refer to [this](https://x.com/mouaamn/status/2019974423160451238).

Imagine your daughter has written a program that computes the area of a rectangle. You run it, and get `-6`. You just know that's wrong. Why? Because no shape has a negative area. So, she fixes the bug, and gets `6`. Now that just might be right. The point here is that unless we have some idea of what a correct answer will be like, we have no clue whether the result is plausible.

> What we must do before making fools of ourselves by delivering a program that produces ridiculous results is just to check that the answer is plausible.

_Estimation_ is a noble art that combines common sense and some arithmetic applied to a few facts.  
_Guesstimation_ combines guessing with a bit of calculation.  
Some people are good at doing estimates in their head, but I prefer doing it on a whiteboard.

_Systematic testing_ is executing a program with a large and systematically selected set of inputs and comparing the results with what was expected.  
A run with a set of inputs is called a _test case._  
Systematic testing can't be done by humans.

## Writing a program

In this chapter we write a calculator. Writing one requires experience, a mentor, or literature. People been writing calculators for decades (50+ years), and how to write one has a standard answer.

> Writing a program starts with a problem; that is, a problem you want to write a program to help solve.

First, we tokenize the input to be able to look at it in convenient ways. Then, we write a _grammar_ to teach the program how to understand the input. For example, `2+10/5` is `2+(10/5)` and not `(2+10)/5`. Then, a program that implements the rules of that grammar.

A _token_ is a sequence of characters that represents something we consider a unit.  
_Tokenizing_ is reading characters and assembling them into tokens.  
~The notion of (name, value) pairs.

A program that implements a grammar is called a _parser_ or a _syntax analyzer._

Here's a grammar:

    Expression:
        Term
        Expression "+" Term
        Expression "-" Term
    Term:
        Primary
        Term "*" Primary
        Term "/" Primary
    Primary:
        Number
        "(" Expression ")"
    Number:
        floating-point-literal

The last rule says that “a Number is a floating-point-literal.” The next-to-last rule says that “a Primary is a Number or a `'('` followed by an Expression followed by `')'`.”

Could you articulate an explanation in sufficient detail and precisely enough for a computer to understand how you do `2+10/5`? Grammar is the most powerful tool/notation for that.

---

When you work on a problem you repeatedly go through these stages:

- Analysis: Figure out what should be done and write a description of your understanding of the problem. Such a description is called a _set of requirements_ or _specification._
- Design: Create an overall structure for the system, deciding which parts the implementation should have, how these parts should communicate.
- Implementation: Write the code, debug it, and test it.

Here are some suggestions for problem solving: 

- Given specification.
  - Is it clear? Don't be a feature creep, and ask too much.
  - Does it sound manageable given the time, skills, and tools available? There's a little point in starting a project you couldn't possibly complete.
- Try breaking the problem into manageable parts.
  - Do you know of any tools, libraries, etc. that might help?
  - Look for parts of the program that can be separately described.
- Build a small initial version that solves the key part of the problem _(prototype)._
- Build a full solution by using parts of the prototype.

_Pseudo code_ describes the main logic of a program.

---

## Completing a program

We made a prototype of a calculator. Now that we have a prototype we can experiment, try out ideas, and come up with a better version.

When we have a program that “works.” We try feeding the program with as much input in the hope of making it misbehave; that is, we try finding errors before somebody else finds them.  
There are people that break “things” for a living, called _testers._

The `%` operator works only on integers, because it doesn't want to duplicate fmod. The fmod function is defined as `x-y*int(x/y)`.

Even the “prompt” and the “result indicator” are considered magic-constants.

> Code that is hard to read is where bugs can easily hide.

~Why do we exist when an exception is thrown? The notion of recovering from errors.

The mechanism for storing (name, value) pairs is called _symbol table,_ and it's best done using std::map.

As it happens, we have now seen a simple example of how a compiler works. The calculator analyzes input broken down into tokens and understood according to a grammar. That's exactly what a compiler does. After analyzing its input, the compiler then produces a representation (object code) that we can later execute. The calculator immediately executes the expressions it has analyzed; programs that do that are called interpreters rather than compilers.

## Technicalities: functions, etc.

We consider how to express ideas as code far more interesting than the technical details of the programming language that we use to express those ideas. However, we don't always have a choice. Your programming language is a foreign language for which you need to look at “grammar and vocabulary.”

Most programming concepts are universal, but _language-technicalities_ are specific to a given language.

A _declaration_ is a statement that introduces a name into a scope.

  - Specifying a type for what is named (e.g., a function or a variable).
  - Optionally, specifying an initializer (e.g., an initializer value or a function body).

Examples include: `int a = 5;`, `extern int b;`, `int foo(int);`.

A declaration that fully specifies the entity declared is called a _definition._  
Examples include: `int a = 5;`, `int b;`, `int foo(int n){ return 3*n; };`.

A definition specifies exactly what a name refers to. For example, a definition of a variable supplies the object (the memory). A definition of a function supplies the function body (the executable statements). So, you can't define twice, but you can declare twice or more.

Built-in types don't have _default-constructors,_ but UDTs do. Tho, global variables are default initialized to `0`.  
A _header_ is a collection of declarations. When those declarations are alone in a file. We call it a _header file._

The main reason you don't want global variables is because it's hard to keep track of who modifies a global variable. Also, because the order of initialization of global variables in different translation units is undefined. A good program will have one, two or even none, global variables. [See](https://pastebin.com/hDGavP3V).

A const-reference doesn't require an lvalue. So that:

    void foo(const int& cr);

    foo(3); // means: __compiler_generated = 3; foo(__compiler_generated);

such a compiler-generated object is called a _temporary object,_ or just a _temporary._

When a function is called, the language implementation sets aside a data structure, called _function-activation-record,_ containing a copy of all its parameters, and local variables (the implementation considers parameters, local variables). For example, consider the previous code fragment:

    ╔═════════════════════╗
    ║cr                   ║
    ║Implementation stuff ║
    ╚═════════════════════╝

each time we call a function, the “stack of activation records” or just called the “stack,” grows by one. It follows the rule “Last in, first out.” The “Implementation stuff” varies from implementation to implementation, but it basically has the information needed for a function to return to its caller or return a value to its caller.

A constexpr function may not have _side effects._  
Destruction happens in the reverse order of construction.

A name composed of a namespace (or a class name) and a member-name combined using `::`, is called a _fully qualified name._ This doing is called “qualification.”

    using std::string; // a using declaration
    using namespace std; // a using directive

## Technicalities: classes, etc.

A type is called “built-in” if the compiler knows how to represent objects of the type, and which operations can be done on it without being told by declarations supplied by a programmer in source-code.

User defined types (UDTs) include the ones in the standard library, and the ones you will declare once you get the technicalities under your belt. We consider the standard library types, UDTs, because they are built from the same primitives and with the same techniques we use to build UDTs; the standard library builders don't have special privileges that you don't have.

The help from a type, comes in two forms:

- Representation: the data that represents an object — called its _current state/value._
- Operations.

C++ provides two kinds of UDTs: classes and enumerations.  
If you think of something as a separate entity, it's likely that you should define a class to represent that “thing.” A class should always represent a concept; that is, it shouldn't be just a collection of data and functions.

Usually, we think of a class as having an _interface_ plus an _implementation._ The users can access the interface directly, but the implementation indirectly through the interface. The interface is identified by the label `public:`, and the implementation by the label `private:`.  
We put the interface first, because it's what most people are interested in.

> Everything that's tedious is error-prone!

In C++98, people used `()` to delimit an initializer list.  
Member functions can't be forgotten or overlooked, especially constructors.  
The `: y{ yy }, m{ mm }, d{ dd }` is called a _member initializer list._

We design our types so that values/states are guaranteed to be valid. The notion of a _valid value (or state)_ of an object.  
What constitutes a valid value is called an _invariant._  
What does it mean for a value to be valid (what is the invariant)?  
If you can't think of an invariant, you are probably dealing with plain data. If so, use a struct.

Writing a member function definition within a class definition has two primary effects:

- The function will be _inline._
- The class definition grows larger.

An _enum_ (called an enumeration) is a UDT that specifies a set of symbolic constants (called _enumerators_).  
There are two types of enums:

- enum classes (also called “scoped enumerations”).
- plain enums.

Prefer enum classes over “plain” enums, and expect seeing “plain” enums in older code, because they were introduced in C++11.

Overload operators only when you are certain that you need them. Also, define them only with their conventional meaning. For example, `+` should do addition. So, you don't confuse others.

There are two conventions in writing dates:

- Day-Month-Year (DMY): UK.
- Month-Day-Year (MDY): USA.

A const object can only call const member functions, because they promise to not modify a representation.

Keep interfaces minimal (though complete), because a small interface is easier to learn and comprehend. A member function that can be implemented as a free-standing, helper function, should be implemented as so. Note: not letting a lot of access to a representation is important.

_Helper functions_ take arguments of the classes they are helpers of. Helper functions are also called _convenience functions_ and _auxiliary functions._ Helper functions are a design concept.

## Input and output streams

Most operating systems separate the detailed handling of I/O devices into device drivers, and programs then access the device drivers through an I/O library that makes I/O from/to different sources appear as similar as possible.

Without device drivers we would have to directly address each kind of device on the market, in our programs.

    input device -> device driver -> input library -> our program -> output library -> device driver -> output device

with a model like this, input and output can be seen as streams of bytes handled by the input/output library.

An _ostream_ turns values of various types into a sequence of characters. Then sends it somewhere, and that “somewhere” could be a file, a console, the main memory, or another computer.

An _istream_ composes values of various types from a sequence of characters. It gets those characters from “somewhere.”

Input and output are first stored in a _buffer_ — it's like a staging phase.

With an istream, the buffering can be quite visible to the user. When you use an istream that is attached to a keyboard, what you type is left in the buffer, and you can use “backspace” to change your mind, until you hit enter.

A _file_ is simply a sequence of bytes numbered from 0 and upward.  
A file has a _format;_ that is, it has a set of rules that determine what the bytes mean. For example, if we have a text file, the first 4 bytes will be the first four characters.

> We can make sense of bits in a file only if (and only if) we know the file's format.

When a file stream goes out of scope, its associated file is closed. When a file is closed, its associated buffer is “flushed;” that is, the characters from the buffer are written to the file.  
Opening the file using a constructor, and relying on the destructor to take care of closing the file is the ideal.

The reasons for input operations failing are limitless, but the std::istream limits them to four cases, called the _stream state:_

- good
- eof
- fail
- bad: something serious happened

If an input operation encounters a simple format error, it lets the stream `fail()`, assuming that you might be able to recover, or throws an exception if there's no chance of recovery. On the other hand, if something really nasty happens, such as a bad disk read, the input operation lets the stream go `bad()`.  

The main design problem with overloading output operators is that different people might prefer the output to look different.

    cout << 2 << 4; // means: operator<<(operator<<(cout, 2), 4);

Overloading an input operator is basically an exercise in error handling.

File formats are often peculiar, and we don't always have the freedom to choose a file format. If a format is too awful, we could write a format-conversion program, or simply just deal with that awful format. After all, files are just the way they are, and we have to deal with them.

## Customizing input and output

As programmers we, prefer _regularity;_ treating all objects and input sources equivalently, and imposing a single standard on how to represent objects entering and exiting the system give the cleanest, simplest, most maintainable, and often the most efficient code.

Hexadecimal is popular for outputting hardware related information. The reason is that a hexadecimal digit exactly represents a `4` bit value. Thus, two represent a byte, four represent two bytes (half a word), and eight represent four bytes (a word or a register). When C was first designed, octal was popular, but now it's rarely used.

The “tab” character stands for “tabulation character.”

std::hex, std::dec, std::oct, std::showbase, std::noshowbase are called _manipulators,_ and they stick/persist. Though, not all manipulators persist. Take `setw()` as an example.

Seeing a value without a base can be confusing. For example, the decimal `11` is `13` in octal.  
Decimals don't have a base, hexadecimals have `0x` or `0X`, and octals have `0`.

std::defaultfloat chooses between std::fixed, and std::scientific based on who gives the most accurate representation.  
_Precision_ is `6` by default, and its meaning depends:

- defaultfloat: precision is the total number of digits.
- fixed and scientific: precision is the number of digits after the decimal point.

When output doesn't fit on a field (it's considered an overflow), the ostream breaks the output format. Bad formatting is always preferable to “bad output data.”

What a stream associated to a file can do, depends on its modes (properties).

When moving from character-oriented I/O to _binary I/O_, we give up our usual `<<` and `>>` operators, because they turn values into character sequences. We use `write()` and `read()` instead.

Every file opened for reading has a _read/get position,_ and every file opened for writing has a _write/put position._  
It's undefined to seek beyond the end of a file.

## A display model

The iostream library is oriented toward reading and writing streams of characters. The only supported graphical notion is the notion of “graphical position” that is supported using the newline and tab characters. You can embed notions of color, two-dimensional positions, etc. in one-dimensional stream of characters using _typesetting and markup languages_ such as TeX, LaTeX, HTML, etc.

The connection between characters written using those languages and what appears on the screen is indirect, governed by a program that interprets those commands. On the contrast, the notion of graphics is direct correspondence between the objects in memory and the images on the screen. For example, a Circle object is a circle on the screen.

The model is as follows: we create objects (such as a Square) from basic objects provided by a graphics system (such as a Line). We attach those graphics objects to a Window object. Then a program we can think of as “display engine” or as “GUI library” takes the objects attached to our window and draws them on the screen. The GUI library delegates most of its work to the OS.

We use a GUI library/toolkit called “FLTK” to support all operating systems, and we use simple interface classes to simplify FLTK.

    Our code -> Our interface library -> A graphics/GUI library (FLTK) -> The operating system -> Our screen.

A _computer screen_ is a rectangular area composed of pixels.  
A _pixel_ is a tiny spot that can be given a color.  
A _Window_ is a rectangular region of a screen devoted to some specific purpose, and controlled by a program.  
The area of a window that you can draw on is referred to as a _canvas,_ and sometimes as “the inside of a window.”  
Some screens have bigger pixels than others.

Line, Lines, Polygon, Axis, Rectangle, Text, and Image, all derive from Shape — directly or indirectly. Simple_window derives from Window.  
Shape is called a “base class” for them, and they are called “derived classes.” For example, Shape is a “base” of Line.

A lot of the shapes in our modern world are rectangles, because it's the simplest shape to deal with. For example, it's easy to describe a rectangle, it's easy to tell whether a point is inside a rectangle or outside it, it's easy to get hardware to draw a rectangle of pixels fast. So, that's why rectangle UDTs are usually defined separately. Rectangles are special in that they are easy to draw.

Making a rectangle by placing points in the right places isn't enough to make a rectangle. For example, a Polygon doesn't represent a Rectangle in memory — adding a fifth point proves it. The same thing applies to making a Polygon using a Closed_polyline — adding a point that makes an intersectional line proves it. And the same thing applies to making a circle using an ellipse by making `major = minor` — changing either proves it.

## Graphics classes

Graphics and GUI libraries provide lots of facilities. By “lots” we mean hundreds of classes, and often functions for each. Reading a documentation is daunting! It can also be exciting — looking at the facilities can make you feel like a child in a candy store.

One purpose of our interface classes is to reduce the shock delivered by a full graphics/GUI library.

You can only change the access-level of non-constructors with `using-declarations`. You can also use them to introduce members into a scope.

“Poly” is a Greek word for “many.” A Closed_polyline connects the last Point with the first, where as an Open_polyline doesn't.

std::vector has a default constructor, and a std::initializer_list constructor.  
Vector_ref stores named and unnamed objects.

The reason for restricting Text's string to be a single-line is to ensure portability across systems. Don't try to put `\n` as it's undefined.

## Graphics class design

Our ideal is a minimal interface that allows us to do what we want. We also want our interfaces to have a common, style; that is, the same operations having the same name, taking arguments of the same types, and in the same order.

Shape's constructors are all _protected._ That means they can only be used by derived classes. In other words, Shape can only be used as a base for classes. The purpose is to ensure that we can't create Shape objects directly. Think about it! What does a shape look like? The only reasonable response is the counter question “What shape?” Shape is an abstract concept.

A class is _abstract_ if it can be used only as a base class.  
A class that can be used to create objects; that is, the opposite of an abstract class, is called a _concrete_ class.

Note that “abstract” and “concrete” are simply technical words for everyday distinction. We might go to the store to buy a camera. However, we can't just ask for a camera and take it home. What brand of camera? Which particular model camera? The word “camera” is a generalization; it refers to an abstract notion. An Olympus E-M5 refers to a specific kind of camera, which we might acquire a particular instance of: a particular camera with a unique serial number. So “camera” is like an abstract (base) class; “Olympus E-M5” is much like a concrete (derived) class, and the actual camera in my hand would be much like an object.

_Virtual functions_ is the ability to define a function in a base class, and have a function of the same name and type in a derived class called when a user calls the base class function. This is often called _run-time polymorphism,_ _dynamic dispatch,_ or _run-time dispatch,_ because the function called is determined at run-time.

Circle consists of two parts: Shape and Circle. Imagine copying only the Shape part. That's called _slicing._ The Circle part is sliced off. That's why we disable copy operations for base classes. [See](https://pastebin.com/VwgDvMFR).

_Derivation_ is a way to build one class from another so that the new class can be used in the place of the original. This is often called _inheritance,_ because the derived class (also called “subclass”) inherits all the members of its base (also called “superclass”).

Inheritance, run-time polymorphism, and encapsulation is the most common definition of object-oriented programming.  
C++ supports other programming styles other than OOP such a as generic programming.  
C++ borrowed its key mechanisms from Simula67 ([67](https://www.youtube.com/watch?v=L7ejl_Hj3A8)), the first language to directly support OOP.

One more piece of data is added to an object of a class with virtual functions: a pointer called `vptr` pointing to an address of a static `vtbl` that contains the virtual functions. For example, a Circle inherits from Shape which has 2 virtual functions, and then it overrides one. So the `vtbl` would look like this:

    ╔═════════════════════╗
    ║Circle::draw_lines   ║
    ║Shape::move          ║
    ╚═════════════════════╝

Each object of Circle will have its own `vptr` pointing to the same `vtbl`. [See](https://x.com/mouaamn/status/2040044852579295372).

Defining a function of the same name and type of a virtual function from a base class so that the function from the derived class is put into the `vtbl` instead of the version from the base is called _overriding_.

Functions must be declared `virtual` only in class declaration.  
`struct Foo : Doo` is by default public derivation, but `class Foo : Doo` is by default private derivation. The base is said to be a public or a private base. Though you could be explicit by specifying `public` or `private` keyword.

You can get the compiler to check if a function overrides or not by using the `override` keyword.

If you want to become a language lawyer you need to study Stroustrup, The Design and Evolution of C++ and The C++ Programming Language, and the ISO C++ standard. We don't recommend becoming a language lawyer (someone knowing every little detail of the language definition); being a programmer (whatever you call someone who actually uses the language) is much more fun and typically much more useful to society.

One way to make an abstract class is by making its constructors protected. Another, is by making _pure virtual functions_. A pure virtual function only adds `= 0;` to a virtual function declaration. A derived class must override all pure virtual functions or else it will become abstract too.

If a base of class D is private, its public and protected members can be used only by members of D.  
If a base of class D is protected, its public and protected members can be used only by members of D, and members of classes derived from D.  
If a base is public, its public members can be used by all.

We want derivation for two reasons:

- Interface inheritance: a function expecting a Shape can accept a Circle, and use Circle through the interface of a Shape.
- Implementation inheritance: we can use the facilities offered by Shape.

> Classes, inheritance, encapsulation, and run-time polymorphism are among the most powerful tools for structuring systems.

## Graphing functions and data

The following is a type alias for a function pointer:

    using Fct = double (*)(double);

Consider the following code fragment:

    std::function fct{ [](double x) { std::cout << x << '\n'; } };

the `[](double x) { std::cout << x << '\n'; }` is a _lambda expression;_ that is, it's an unnamed function. The `[]` is called a _lambda introducer,_ it can capture a name, but when it does, it can't convert to a function pointer. After the lambda introducer, the lambda expression specifies what arguments are required, and what actions to be performed. The return type can be deduced from the lambda body, but you can explicitly specify it: `[](double x) -> double { std::cout << x << '\n'; }`. Tho, the ideal is not to.

> Displaying data is a highly skilled and valued craft. When done well, it combines technical and artistic aspects and can add significantly to our understanding of complex phenomena.

Adjacent string literals such as `"Mouaamn's unclear " "destiny."` get concatenated by the compiler.

## Graphical user interfaces

Consider a physical calculator, its UI is its buttons and screen. For a user like you who has a monitor, a keyboard, and a pointing device, the interface of a program can be of three:

- console user interface (CUI): iostreams.
- graphical user interface (GUI): Win32, FLTK.
- web user interface (WUI): HTML, and usually a scripting language.

A _callback function_ is a function you give (e.g., to a GUI system) to be called later.

A GUI system like FLTK (and the operating system) can be used by programs written in a variety of languages. So, it can't impose C++ styles on all users. In particular, it does not know about our Simple_window class or our Button class. In fact, it doesn't know about classes or functions at all. The type required for a callback function is chosen so that it's usable from the lowest level of programming including C and assembly. A callback function returns no value and takes two addresses as its arguments. We can declare a C++ member function that obeys those rules like this:

    static void cb_next(Address, Address pw) 
    // address of the widget which triggered the callback 
    // address of the window containing the widget 
    {
        reference_to<Simple_window>(pw).next();
    }

The `Address` type specifies an address of “something in memory.” We are so close to the hardware and don't get the usual help from the language, so we can't use C++ references here. The `reference_to<Simple_window>(pw)` casts the raw address to a `Simple_window&`.

Yes, _widget_ really is a technical term. A more descriptive, but less evocative, name for a widget is a _control._ We use widgets to define forms of interactions (e.g., button) with a program through GUI. [See](https://learn.microsoft.com/en-us/windows/win32/controls/window-controls).

If you forget to name a local variable, the compiler will delete it, assuming that you aren't making use of it.

When code is managed by a GUI system, a thrown exception may never find a handler, because the GUI system or the operating system may be oblivious to C++ exceptions; that is, it could be “eaten.”

GUI is a huge topic. Much of it has to do with style and compatibility with existing systems. Furthermore, much has to do with a bewildering variety of widgets (such as a GUI library offering many dozens of alternative button styles) that would make a traditional botanist feel quite at home. One thing you should be aware of is that most GUI systems provide a “GUI builder” that allows you to design your window layouts graphically and attach callbacks and actions to buttons, menus, etc. specified graphically. It's worth using to reduce the tedium of writing “scaffolding code.”

## Vector and free store

The std::vector is called an “STL container.”

The `*` operator is called the _contents of_ operator, or the _dereference_ operator.

When you start a typical program, the compiler sets aside memory for your code (called _code storage_ or _text storage_), and for the global variables you define (called _static storage_). It also sets aside memory to be used when you call functions (called _stack storage_ or _automatic storage_). The rest of computer's memory is free for other uses (called _free store_ or the _heap_) and is available through the `new` operator.

There are “smart pointers” in STL that compensate for the weaknesses of the low-level built-in pointers. Such as not knowing how many objects a pointer points to.

Beware that compilers often have a “debug mode” where they by default initialize variables to a predictable value. Turning off the debug features to ship a program, to run an optimizer, or simply to compile on a different machine, a program may suddenly run differently, because of uninitialized variables.

    int* p = nullptr; // C++11
    // both used in older code
    int* p = NULL;
    int* p = 0;

A deleted memory isn't considered `nullptr`.  
An uninitialized pointer isn't `nullptr` by default (~~unless you are in debug mode~~).

The following are UB (undefined behavior):

    int* p{ new int[3] };
    delete p; // should been delete[];

    int* p2{ new int[3] };
    ++p2;
    delete[] p2; // delete needs the original pointer that points to the first element

You can't `delete` twice, because the _free store manager_ may have “recycled” the memory. Tho, that doesn't apply to null pointers.

Why do we have to bother with freeing memory? Can't the compiler figure out when we don't need a piece of memory anymore and just recycle it without human intervention? It can. That's called _automatic garbage collection_ or just _garbage collection._ Unfortunately, it isn't cost-free and ideal for all kinds of applications. You can plug one into your C++ program. [See](https://www.hboehm.info/gc/).

A reference and a pointer are both implemented using a memory address. They just use that address differently to provide you with slighlty different facilities.

> Programmers consider leaks as a proof of sloppiness.

Both the `.` and the `->` operators are called _member access operators._

C++ offers two casts that are nastier than `static_cast<T>()`:

- `reinterpret_cast<T>()`
- `const_cast<T*>()` casts away `const`

_Lists_ are among the most common and useful data structures. A list is made out of “links” where each link holds some information and pointers to other links. The implementation of links is one of the classical uses of pointers. In a _doubly-linked list,_ a link points to a predecessor and a successor, but in a _singly-linked list_ it only points to a successor.

## Vectors and arrays

We pass an std::initializer_list by value, because it's simply a handle to elements allocated “elsewhere.”

Copying could mean two things:

- Shallow copy: copies only a pointer so that the two pointers now refer to the same object.
- Deep copy: copies what a pointer points to so that the two pointers now refer to distinct objects.

Types that provide shallow copy (like pointers and references) are said to have _pointer semantics_ or _reference semantics_ (they copy addresses). Types that provide deep copy (like std::string and std::vector) are said to have _value semantics_ (they copy values pointed to).

The copy operations the compiler defines by default do shallow copy.

The funny `&&` notation is called an _rvalue reference._ We use it to define move operations.

A constructor that takes a single argument defines a conversion from its argument type to its class. Such “implicit conversions” can cause undesirable effects. You can suppress it using the `explicit` keyword.

> It's a pity that constructors aren't explicit by default; if in doubt, make any constructor that can be invoked with a single argument explicit.

The name of a C-style array decays to an rvalue pointer, pointing to the first element. The reason is to avoid accidentally passing large amounts of data by value.

Only string literals are zero-terminated. So, something like `char arr[3]{ 'a', 'b', 'c' };` isn't zero-terminated, but `"abc"` is.  
Zero-terminated strings are usually called “C-style strings.” Also, `'\0' == 0`.

“Caveat emptor!” is Latin for “buyer beware.” It's a principle in commerce that the buyer alone is responsible for assessing the quality of purchase before buying. So, the seller could hide defects from the buyer, and one way to address this is to bind a warranty.

## Vector, templates, and exceptions

We rarely just use one `push_back()`. So, we can optimize our programs by anticipating such “repeated” changes in size. In fact, all std::vector implementations keep track of both the number of elements and the amount of “free space” reserved for “future expansion.” Usually referred to as _free space_ or just _space,_ and you can obtain it using `capacity()` or change it using `reserve()`. Note that `reserve()` never decreases allocation, and both `push_back()` and `resize()` use it internally.

By convention, an assignment operator returns a reference to the object assigned to. The notation for that is `*this`.  
We can check for self-assignment like this `&arg == this`, and it can be a huge optimization.

A _template_ is a mechanism that allows a programmer to use types as parameters (so a “type/template parameter” instead of an “int parameter”) for a class or a function. The compiler then generates a specific class or function when we later provide types as arguments.

We call a class template a _type generator._  
The process of generating types (classes) from a class template given template arguments is called _specialization_ or _template instantiation._ For example, `std::vector<double>` and `std::vector<int>` are said to be specializations of std::vector. 

Template instantiation is horrendously complicated, but that complexity is in the domain of the compiler writer, not the template user.  
Template instantiation takes place at compile-time or link-time.

Instead of writing `template<typename T>` you can write `template<class T>`. They mean the same thing, but people prefer `typename`, “because it's clearer,” and “nobody confuses `typename` thinking it only allows UDTs as template arguments.” We are of the opinion that `class` already means type, so it makes no difference. Also, `class` is shorter.

The simplest definition of _generic programming_ in C++ is “using templates.” That definition is a bit too simpleminded, tho. We shouldn't define fundamental programming concepts in terms of programming language features. We think that the most useful simple definition is: writing code that works with a variety of types presented as arguments, as long as those argument types meet specific syntactic and semantic requirements. For example, the type of a std::vector must support copy operations.

When what we parameterize is a class, we get a _class template,_ what often called a _parameterized type_ or a _parameterized class._ When what we parameterize is a function, we get a _function template,_ what often called a _parameterized function_ and sometimes also called an “algorithm.” Thus, generic programming is sometimes referred to as “algorithm-oriented programming”; the focus is more on the algorithms than the data types they use.

“Polymorphism” is a Greek word for “many shapes.” 
This form of generic programming relying on explicit template parameters is called _parametric polymorphism._ In contrast, the polymorphism you get from using class hierarchies and virtual functions is called _ad hoc polymorphism._ The reason that both are called “polymorphism” is that each relies on the programmer to present the many versions of the concept by a single interface.

A _concept_ is a set of requirements on a template argument.  
Some C++14 compilers support concepts (the `requires` keyword and some predicate functions) as an extension, but mine, MSVC, doesn't. So, I should specify my requirements in comments instead:

    template<typename T> // requires Element<T>()
    class vector{ //... };

For a function template, the compiler can deduce template arguments from function arguments.

`std::allocator.destroy()` and `std::allocator.construct()` were deprecated in C++17 and removed in C++20.

`at()` does range checking, but `[]` doesn't:

- Efficiency: `[]` is faster due to being unchecked.
- Constraints: exceptions may not be acceptable in some environments.

In std_lib_facilities.h there's `Vector` that inherits from std::vector, but abstracts `[]` operators to do range checking. There's also the nasty `#define vector Vector` macro. That means whenever you write `vector` the compiler sees `Vector`. The same thing with `String` and std::string. Mind blowing!

We call an object such as a std::vector, that is responsible for releasing a resource, the _owner_ or a _handle_ of the resource.  
Acquiring in a constructor and releasing in a destructor is a technique called “Resource Acquisition Is Initialization” (RAII).

You can re-throw in a catch-block using just `throw;`.

Types of guarantees:

- The Basic Guarantee: [see](https://pastebin.com/2zhiVBru): all standard library code provides the basic guarantee.
- The Strong Guarantee: the basic guarantee + no side effects. It is the ideal.
- The No-throw Guarantee

Instead of a guarantee, we could use the RAII technique. By using something like std::unique_ptr, or creating our own UDT that uses RAII.  
You should prefer RAII over the guarantees, because try-catch-blocks make the code ugly.

Assigning two std::unique_ptr to the same object is disallowed to prevent confusion. If you really need to tho, you can use std::shared_ptr.  
std::unique_ptr's default deleter uses `delete` instead of `std::allocator.deallocate`. Which can be UB if what it stores is acquired using `std::allocator.allocate`.

Providing hints is difficult when working with templates, because types can be anything.

## Containers and iterators

The STL is only the parameterized (specialized) part of the ISO C++ standard library.  
You can refer to std::vector as being part of both “the STL” and “the standard library.”

The STL is a framework designed by Alex Stepanov. The ideal was simplicity, “generality,” and elegance of mathematics.

The central concept of the STL is the “sequence.” From the STL point of view, any collection of data is a sequence. A sequence has a beginning and an end. We identify the beginning and the end of a sequence by a pair of iterators. An _iterator_ is an object that identifies an element of a sequence.  

The programmer knows about iterators (not how they get to the data), and the data provider supplies iterators (without exposing details of how the data is stored). To quote Alex Stepanov:

> The reason STL algorithms and containers work so well together is that they don't know about each other.

instead, they both understand sequences defined by pairs of iterators.

In the standard library we have `std::vector<T>::iterator`, `std::list<T>::iterator`, `std::map<K, V>::iterator`, etc.  
All the standard library containers are defined in terms of the type-aliases: `value_type`, `size_type`, `iterator`, `const_iterator`, etc.

range-for-statements are defined in terms of `begin()` and `end()` iterators.  
STL algorithms return `end()` to indicate “not found.”

In a list you can add and remove elements without moving other elements.  
You could represent a document as a `std::list<vector<char>>`.  
`insert()` and `erase()` are called “list operations.”

`std::advance` moves an iterator `p` `n` times.  
`std::advance` for a `std::list<T>::iterator` will move one at a time (`++`, `--`), but for a `std::vector<T>::iterator` it will directly go to the element (`[]`).

An _input iterator_ allows reading via `*`: `std::istream_iterator<T>`.  
An _output iterator_ allows writing via `*`: `std::ostream_iterator<T>`.  
A _forward iterator_ provides `++`.  
A _bidirectional iterator_ provides both `++` and `--`.  
A _random-access iterator_ provides `[]`, `+`, and `-`. 

A _dependent name_ is a name that depends on a template parameter.  
`typename` tells the compiler that the dependent name is an actual type.

## Algorithms and maps

A _predicate_ is a function that returns a `bool`.  
A _function object_ is an object that behaves like a function.  
The “call operator” is also called the “application operator.”

The STL makes use of function objects for more generality and flexibility.  
Most STL algorithms help with data managment (sort, find, etc.), and only a few help with numerical computations and are found in `<numeric>`.  
There are many binary function objects defined in `<functional>` such as std::multiplies, std::plus, std::minus, std::divides, etc.

A _tree_ is made up of “nodes.” A _node_ holds a key, its corresponding value, and two pointers to descendant nodes.  
A tree is _balanced_ if there are an approximately equal number of nodes in each side. Being “balanced” minimizes the average number of nodes we have to visit to reach a node.  

A _map_ is bascially a sequence of (key, value) pairs where you can define the order. It's made out of a “balanced tree.”  
An _unordered map_ is a map, but made out of a “hash table” instead, where you can't define the order.  
Data structures similar to map are called _associative arrays._  

If you `[]` a map with a key that doesn't exist, it inserts it with a default value.  
By default, the order of the nodes in std::map is defined by `std::less<Key>`.  
In CS a tree grows downward from the root.  

> We don't have to understand trees or hash-tables to use maps, but it's reasonible to assume that professionals understand at least the fundamentals of their tools.

A _ticker symbol_ is an abbreviation of a company name where a “terse” representation is needed.  

A _set_ is a map, but without values, only keys.  
When we insert keys into a set, duplicates are ignored.

One a sequence is sorted, we no longer have to search from the beginning using `find()` (called _linear search_); we can use the order to do a _binary search._ It works like this:

- If the middle element equals `x` we found it
- If `x` is less than the middle element we search to the left
- Else we search to the right
- If we reached the end without finding `x` there is no element with the value `x`

and it's done using either `binary_search()` or `equal_range()`. All assume and require that the sequence is sorted or else UB gonna happen.  

## Ideals and history

> When someone says, “I want a programming language in which I need only say what I want done,” give him a lollipop.

> He who does not know history is condemned to repeat it.

Most (~95%) of history is bunk, so we have to choose which parts of history to know and which to discard.

A _programming language_ is a tool for instructing machines. It can be _general-purpose_ or _special-purpose._  
There are a lot of programming languages. The rate of language invention is “about the same” as the rate of “language death.”

---

<img src="https://i.imgur.com/lJj5Yjf.jpeg" alt="David Wheeler" width="380">  

In 1949, David Wheeler wrote the first real program ever to run on a stored-program computer (the “table of squares” program). He's one of about ten people who have a claim on having written the first compiler. He invented the function call. He wrote a brilliant paper on how to design libraries in 1951; that paper was at least 20 years ahead of its time. He was the co-author of the first book about programming. He received the world's first Ph.D. (from Cambridge in 1951) in computer science and later made major contributions to hardware and algorithms. He did most of his important work as a grad student. He worked as a professor at Cambridge and a Fellow of the Royal Society (FRS). He was also Bjarne's Ph.D. thesis advisor.  

---

The three most important languages in the 50s were Fortran, COBOL, and Lisp — to which most modern languages trace their ancestry.   

---

In 1956, _Fortran_ was designed by a team at IBM led by John Backus, and was the most significant step in the development of programming languages. “Fortran” stands for “formula translation.” It allowed programmers to write linear algebra much as they found it in textbooks. It also allowed arrays, loops, math functions (e.g., `sin(x)`), I/O, and user made functions and libraries. The notation was also machine independent therefore Fortran was considered the first high-level language. Fortran was, and still is, famous in the domain of scientific and engineering calculations and has been under continuous evolution ever since (Fortran, II, III, IV, 66, 77, 90, 95, 2003, etc.).  

---

In 1959-60, _COBOL_ was designed by a committee at U.S. Department of Defense and a group of major computer manufacturers to address the needs of business-related computing. “COBOL” stands for “common business-oriented language.” The emphasis was on data manipulation: copying, storing, reading, printing, etc. It was hoped/claimed that COBOL was so close to “business English” that managers could program and programmers would soon become redundant. That's a hope we heard frequently from managers keen on cutting the cost of programming. Now AI is making it “true.” The design was built directly on the FLOW-MATIC language invented by Grace Hopper. One of her contributions was the use of close-to-English syntax (as opposed to the math notation pioneered by Fortran and still dominant today). (COBOL, 60, 61, 65, 68, 70, 80, 90, and 04).  

<img src="https://i.imgur.com/qa8v1Pq.jpeg" alt="Grace Hopper" width="380">  

Grace Hopper had a Ph.D. in math from the Yale University. She worked for the U.S. Navy on the first computers during World War II. She is often credited with being the first person to call an error in a computer a “bug.” She was among the early users of the term and documented a use:

<img src="https://i.imgur.com/Al71AN5.png" alt="Grace Hopper" width="380">  

---

In 1958, _LISP_ was designed by John McCarthy at MIT for linked-list and symbolic processing (hence its name: “LISt Processing”). LISP was (and still is) interpreted as opposed to compiled. There are dozens (most likely hundreds) of LISP dialects. The most popular dialects are Common Lisp, and Scheme. This family of languages (LISP dialects) has been (and is) the mainstay of AI research.  

<img src="https://i.imgur.com/lj2P5hC.png" alt="John McCarthy" width="380">  

John McCarthy had a Ph.D. in math from the Princeton University. After his memorable work at MIT, he moved to Stanford in 1962 to help found the Stanford AI lab. He was credited with inventing the term “artificial intelligence,” and made many contributions to that field.    

---

In the late 1950s, many felt that programming was getting too complicated, too adhoc, and too unscientific. They felt that the variety of programming languages was unnecessarily great and that those languages were put together with insufficient concern for generality and sound fundamental principles. This sentiment that has surfaced many times since then, but a group of people came together under the auspices of IFIP (the International Federation of Information Processing), and in just a couple of years they created a new language that revolutionized the way we think about languages and their definition. Most modern languages — including C++ — owe much to this effort.  

The “ALGOrithmic Language,” Algol60 was designed by the IFIP 2.1 group. The very notion of a “general-purpose programming language” came with Algol60. Before that languages were scientific (e.g., Fortran), business (e.g., COBOL), list manipulation (e.g., LISP), simulation, etc. Of these languages, Algol60 is most related to Fortran. Unfortunately, Algol60 was seen as “too weird” by many, “too slow” by Fortran programmers, “not supportive of business related processing” by COBOL programmers, “not flexible enough” by LISP programmers, “too academic” by most people, “too European” by many Americans, etc. Though the major problem was that no one knew how to implement it, and that was solved by a team of programmers led by Peter Naur and Edsger Dijkstra:

<img src="https://i.imgur.com/gzX6GP9.png" alt="Peter Naur and Edsger Dijkstra" width="400">  

Peter Naur was educated (as an astronomer) at the University of Copenhagen and worked at the Technical University Copenhagen (DTH) and for the Danish computer manufacturer Regnecentralen. He learned programming early (1950-51) in the Computer Laboratory in Cambridge, England (Denmark didn't have computers that early). He was the co-inventor of BNF (the Backus-Naur form) used to describe grammars and a very early proponent of formal reasoning about programs (Bjarne first — in 1971 or so — learned the use of invariants from Peter Naur's technical articles).  

Edsger Dijkstra studied physics in Leyden but did his early work in computing in Mathematisch Centrum in Amsterdam. He later worked in quite a few places, including Eindhoven University of Technology, Burroughs Corporation, and the University of Texas (Austin). He was one of the designers and implementers of THE operating system — one of the first operating systems to systematically deal with concurrency. THE stands for “Technische Hogeschool Eindhoven” — the university where Edsger Dijkstra worked at the time.  

Although they fixed the implementation issue, the other issues/complaints were still there so they started working on Algol68.  

---

Algol68 was a large and ambitious project. Like Algol60, it was work of “the Algol committee,” but it took “forever” to complete and many were impatient and doubtful that something useful would ever come from that project. One member of the Algol committee, Niklaus Wirth, decided simply to design and implement his own successor to Algol.

In 1970, _Pascal_ was completed and was indeed simple, easy to learn, and after a portable implementation became available it became very popular as a teaching language.  

<img src="https://i.imgur.com/SV8KLq2.png" alt="Niklaus Wirth" width="200">  

Niklaus Wirth was a professor at the Technical University of Switzerland. His Ph.D. in electrical engineering and computer science was from the University of California. Professor Wirth is the closest thing the world has had to a professional language designer. Over period of 25 years, he designed and implemented: Algol W, PL/360, Euler, Pascal, Modula, Modula-2, Oberon, Oberon-2, and Lola (a hardware description language). Wirth describes this as his unending quest for simplicity.   

In the end, Pascal proved to be too simple for industrial success. In the late 1980s, Anders Hejlsberg saved Pascal from extinction by designing and implementing Turbo Pascal. He was educated at the Technical University Copenhagen (DTH) where Peter Naur lectured — it's sometimes a very small world. Andres later designed Delphi for Borland, and C# for Microsoft.  

---

The _Ada_ programming language was designed to be a language for all the programming of the U.S. Department of Defense. In particular, it was to be a language in which to deliver reliable and maintainable code for embedded systems programming. Its most obvious ancestors are Pascal and Simula. The Ada design emphasized: data abstraction (no inheritance until 1995), strong static type checking, direct language support for concurrency.  

The U.S. DoD did not design the language; it designed an elaborate process for designing the language. A huge number of people and organizations contributed to the design process, which progressed through two competitions (first for the best design, second for the best implementation). This immense 20-year project (1975-98) was from 1980 managed by a department called AJPO (Ada Joint Program Office). Ada was named after Lady Augusta Lovelace (a daughter of Lord Byron, the poet). Lady Lovelace could be claimed to have been the first computer programmer, because she had worked with Charles Babbage on a revolutionary mechanical computer in the 1840s. Unfortunately, Babbage’s machine was unsuccessful as a practical tool. Ada is still used today.  


<img src="https://i.imgur.com/Td2X96P.png" alt="Ada and Babbage" width="350">  

---

_Simula_ was developed in the early to mid 1960s by Kristen Nygaard and Ole-Johan Dahl at the Norwegian Computing Center and Oslo University. Simula is almost indisputably a member of the Algol family of languages. However we chose (in this paragraph) to single out Simula because it's the source of most fundamental ideas that today referred to as OOP. It was the first language to provide inheritance and virtual functions. The words “class” for “user-defined-type” and “virtual” for “a function that can be overridden and called through the interface of a base class” come from Simula. In Simula, a program becomes a set of interacting objects rather than a monolith.  

<img src="https://i.imgur.com/X9ZaZQv.png" alt="Kristen Nygaard and Ole-Johan Dahl" width="350">  

In the mid-1970s Kristen Nygaard spent significant time in the computer science department of the University of Aarhus, Denmark (where, at the time, Bjarne Stroustrup was studying for his master’s degree). He had a constant social involvement that lasted over decades. He can be given a fair bit of credit for Norway staying out of the EU. Kristen's master's degree is in mathematics from the University of Oslo. He died in 2002, just a month before he was to receive the ACM's Turing Award — arguably the highest professional honor for a computer scientist.  

In August 2000 Dahl and Nygaard were made Commanders of the Order of Saint Olav by the King of Norway. Even true geeks can gain recognition in their hometown!

---

In 1970, it was “well known” that serious systems programming in particular operating systems had to be done in assembly code and couldn't be done portably. So several individuals and groups set out to challenge that orthodoxy. In the long run, the C programming language was by far the most successful of those efforts.  

Dennis Ritchie designed and implemented the C programming language in Bell Laboratories' Computer Science Research Center in New Jersey. The beauty of C is that it's a deliberately simple programming language sticking very close to the fundamental aspects of hardware. Most of the current complexities were added after his original design and in several cases over Dennis Ritchie's objections.  

<img src="https://i.imgur.com/7GUhda4.png" alt="Ken Thompson and Dennis Ritchie" width="350">  

Together with Ken Thompson, Dennis Ritchie is the co-inventor of Unix, easily the most influential operating system of all times. C was (and is) associated with the Unix operating system and through that with Linux and the open-source movement.  

For 40 years, Dennis Ritchie worked in Bell Labs. He was a graduate of Harvard University (physics); his Ph.D. in applied mathematics was never granted because he either forgot to or refused to pay a small ($60) registration fee.  

<img src="https://i.imgur.com/XPqdghw.png" alt="Brian Kernighan" width="350">  

Brian Kernighan is a computer scientist and a writer. The style of PPP2 is derived in part from the tutorial sections of his masterpiece, The C Programming Language (known as “K&R” after its authors, Brian Kernighan and Dennis Ritchie, although Kernighan had no part in the design of the C language). Over the years, Brian Kernighan has been involved with many influential projects including: AWK — an early scripting language named after the initials of its authors (Aho, Weinberger, and Kernighan) — and AMPL, “A Mathematical Programming Language.”  

For more than 30 years Brian worked in Bell Labs. Bell Labs later became AT&T Bell Labs, which in turn split into AT&T Labs and Lucent Bell Labs. He is a graduate of the University of Toronto (physics); his Ph.D. is in electrical engineering from Princeton University.  

The C Family tree looks like this:

<img src="https://i.imgur.com/IpbrjRG.png" alt="The C Language Family Tree" width="350">  

The origins of C lay in the never completed CPL language in England, the BCPL (Basic CPL) language that Martin Richards made while visting MIT on leave from Cambridge University, and an interpreted language called B made by Ken Thompson. Later C was standardized by ANSI and the ISO.  

CPL was a joint project between Cambridge University and Imperial College in London. Initially, the project had been doen in Cambridge, so “C” officially stood for “Cambridge.” When Imperial College became a partner, the official explanation of the “C” became “Combined.” In reality, it always stood for “Christopher” after Christopher Strachey, CPL's main designer.  

---

C++ was originally designed and implemented by Bjarne Stroustrup in Bell Labs; that is, down corridor from Dennis Ritchie, Ken Thompson, Brian Kernighan, and other Unix greats.  

<img src="https://i.imgur.com/Tg7VcZz.png" alt="Bjarne Stroustrup" width="350">  

Bjarne Stroustrup received a master's degree (in mathematics with computer science) from the university in his hometown, Aarhus in Denmark. Then he went to Cambridge, where he got his Ph.D. (in computer science) working for David Wheeler.  

The work on C++ started in 1979 and led to a commercial release in 1985. After its initial design and implementation, Bjarne developed it further together with friends at Bell Labs and elsewhere until its standardization officially started in 1990. Since then, the definition of C++ has been developed by ANSI (the national standards body for the United States) and since 1991 by ISO (the international standard organization). Bjarne has taken a major part in that effort. The first international standard (C++98) was ratified in 1998 and the second in 2011 (C++11).  

The most significant development in C++ after it's initial decade of growth was the STL. It was the outcome of work — primarily by Alexander (Alex) Stepanov — over decades aiming at producing the most general and efficient software inspired by the beauty and utility of mathematics.  


<img src="https://i.imgur.com/cllY3ln.png" alt="Alexander Stepanov" width="350">  

Alex is a graduate of the University of Moscow and has worked on robotics, algorithms, and more, using a variety of languages (including Ada, Scheme, and C++). Since 1979, he has worked in U.S. academia and industry, notably at GE Labs, AT&T Bell Labs, Hewlett-Packard, Silicon Graphics, and Adobe.  

---

> A professional knows several languages and learns new ones as needed. There is no “one true language.”

## Text manipulation

std::string is an alias for `std::basic_string<char>`.

The idea of _regular expressions_ is to define a “pattern” to look for in a text.  
We use “w” to mean a letter instead of “l,” because l can be confused with 1.  

`\w{2}\s*\d{5}(-\d{4})?`

`?` means optional.  
`*` means 0 or more.  
`+` means 1 or more.  
`|` means “or.”  
`{n}` means exactly n.  
`{n,}` means n or more.  
`{n, m}` means minimum n and maximum m.  
`(` for creating sub-patterns (aka, “grouping”).  
`-` is used to specify a range: `[1-5]` or `[a-z]`.  

The `\w`, `\d`, `\s`, etc. are special characters for the character classes `[:alnum:]`, `[:digit:]`, `[:space:]`, etc.  

To represent the above regex in a C++ string we have to write `"\\w{2}\\s*\\d{5}(-\\d{4})?"`, and if we want to add `"` we also have to backslash it. This got so annoying that C++ and other languages have introduced the notion of _raw string literals:_ `R"(\w{2}\s*\d{5}(-\d{4})?)"`.  

In `std::smatch` the “s” stand for “sub” or “string.”  
`smatch[0]` stores a full-match, but `smatch[1+]` store sub-matches (aka, anything that are sub-patterns: “()”).  

There are two basic uses of regular expression:

- Searching: `regex_search()` checks if any portion of the string matchs the regex.     
- Matching: `regex_match()` checks if the whole string is a match for the regex.  

std::regex checks the syntax and throws an exception of type std::regex_error if it's illegal.  

For a full description of the syntax look up a documentation.  
An implementation of regex may provide more character classes.  