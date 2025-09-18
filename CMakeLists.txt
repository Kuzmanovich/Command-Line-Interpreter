cmake_minimum_required(VERSION 3.31)
project(CLInterpreter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CLInterpreter main.cpp
        Interpreter.cpp
        Interpreter.h
        Parser.cpp
        Parser.h
        Command.cpp
        Command.h
        Commands/EchoCommand.cpp
        Commands/EchoCommand.h
        Commands/WcCommand.cpp
        Commands/WcCommand.h
        Commands/WcOption/WcWords.cpp
        Commands/WcOption/WcWords.h
        Commands/WcOption/WcCharacters.cpp
        Commands/WcOption/WcCharacters.h
        Commands/WcOption/WcOption.cpp
        Commands/WcOption/WcOption.h
        Commands/TimeCommand.cpp
        Commands/TimeCommand.h
        Commands/DateCommand.cpp
        Commands/DateCommand.h
        Commands/TouchCommand.cpp
        Commands/TouchCommand.h
        Commands/PromptCommand.cpp
        Commands/PromptCommand.h
        Commands/TruncateCommand.cpp
        Commands/TruncateCommand.h
        Commands/RmCommand.cpp
        Commands/RmCommand.h
        Commands/HeadCommand.cpp
        Commands/HeadCommand.h
        Reader.cpp
        Reader.h
        Commands/BatchCommand.cpp
        Commands/BatchCommand.h
        Commands/TrCommand.cpp
        Commands/TrCommand.h
        Pipeline.cpp
        Pipeline.h
        IOContext.cpp
        IOContext.h
        Exceptions/Exception.h
        Exceptions/LexicalException.h
        Lexer.h
        Lexer.cpp
)
