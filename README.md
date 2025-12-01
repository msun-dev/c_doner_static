NAME
        **Doner(WIP)** - a Linux application that collects all comments with the ***
    specified and compiles them into one file.

DESCTIPTION
    Doner reads a file and if a comment string provided in -c option encountered
    grabs a line from the end of the -c string untill the escape character (\n)
    met. That line is compiled in the doner.out file or other if the name is
    specified in the -o parameter. Also, optionally, user can remove comment lines
    collected from the original files by providing -r flag.

OPTIONS
    -c (Comment string sequence)
    -o (Output file)
    -r (Remove line)

EXAMPLES
    part of source file:
    ```python
    import opencv #DONE: Added a library            <- this comment will be processed
    ...
    #DONE: A testFunction that does a foo thing.    <- this one will to.
    # Also I ate 100 cookies in one seat.           <- this one is not.
    def testFunction() -> void:
        print("This is a test function.")
    ```

EXIT STATUS
    If any error is encountered this apllication prints a help message
    and returns 1.

BUILDING
    Aha!

CONTRIBUTING
    Oh. Please!

Hey, look, i'm a manpage!
belelelelelelele~
Double dash options???? EW!
