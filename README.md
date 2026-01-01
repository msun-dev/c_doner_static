NAME

    **Doner(WIP)** - a Linux application that collects all comments with the 
    *** specified and compiles them into one file.

DESCTIPTION

    Doner reads a file and if a comment string provided in -c option encountered
    grabs a line from the end of the -c string untill the escape character (\n)
    met. That line is compiled in the doner.out file or other if the name is
    specified in the -o parameter. Also, optionally, user can remove comment
    lines collected from the original files by providing -r flag.

    This is purely static app without any allocs. It has some restrictions like
    1MB per line and 10 chars for comment thingy.

    Also, its just better to use `grep` with `ed` instead. Don't waste your time
    on my app!

WHY THO

    Learning C, sir. Also for fun and giggles.

OPTIONS

    -c (Comment string sequence) - Comment sequence that will be searched for.
    -o (Output file) - Name of the output file
    -r (Remove line) - *Not Implemented* Flag that removes comments specified 
        by -c option.
    [filenames separated by whitespace] - *Not Implemented* If more than one 
    file specified parses them and combines them into one file like this:
        ```
        file_a:
            Done this.
            Done that.
        file_b:
            Bla-bla this.
            Bla-bla that.
        ```

        Don't want that filename if you parse only one file?:
        `tail -n +2 doner.out > doner.tmp && mv doner.tmp doner.out`

EXAMPLES

    part of source file:
    ```python
    import opencv #DONE: Added a library            <- will be processed
    ...
    #DONE: A testFunction that does a foo thing.    <- this one will too.
    # Also I ate 100 cookies in one seat.           <- this one is not.
    def testFunction() -> void:
        print("This is a test function.")
    ```

    or run `./test.sh` and see what happens!

EXIT STATUS

    If any error is encountered this apllication prints a help message
    and returns 1.

BUILDING

    Only on Linux. See `build.sh` for build command

CONTRIBUTING

    Oh. Please!

Hey, look, i'm a manpage!
belelelelelelele~
Double dash options???? EW!
