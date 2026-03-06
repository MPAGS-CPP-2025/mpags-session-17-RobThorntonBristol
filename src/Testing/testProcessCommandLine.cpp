//! Unit Tests for MPAGSCipher processCommandLine interface
#include "gtest/gtest.h"

#include "ProcessCommandLine.hpp"

TEST(CommandLine, HelpFoundCorrectly)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "--help"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_TRUE(settings.helpRequested);
}

TEST(CommandLine, VersionFoundCorrectly)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "--version"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_TRUE(settings.versionRequested);
}

TEST(CommandLine, EncryptModeActivated)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "--encrypt"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherMode, CipherMode::Encrypt);
}

TEST(CommandLine, DecryptModeActivated)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "--decrypt"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherMode, CipherMode::Decrypt);
}

TEST(CommandLine, KeyEnteredWithoutSpecification)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-k"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, KeyEnteredAndSpecified)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-k", "4"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherKey.size(), 1);
    EXPECT_EQ(settings.cipherKey[0], "4");
}

TEST(CommandLine, InputFileWithoutArg)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-i"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, InputFileDeclared)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-i", "input.txt"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.inputFile, "input.txt");
}

TEST(CommandLine, OutputFileWithoutArg)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-o"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, OutputFileDeclared)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-o", "output.txt"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.outputFile, "output.txt");
}

TEST(CommandLine, CipherTypeWithoutArg)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-c"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, CipherTypeUnknown)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-c", "rubbish"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, CipherTypeCaesar)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-c", "caesar"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherType.size(), 1);
    EXPECT_EQ(settings.cipherType[0], CipherType::Caesar);
}

TEST(CommandLine, CipherTypePlayfair)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-c", "playfair"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherType.size(), 1);
    EXPECT_EQ(settings.cipherType[0], CipherType::Playfair);
}

TEST(CommandLine, CipherTypeVigenere)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "-c", "vigenere"};
    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherType.size(), 1);
    EXPECT_EQ(settings.cipherType[0], CipherType::Vigenere);
}

TEST(CommandLine, MultiCipherWithoutArg)
{
    const std::vector<std::string> cmdLine{"mpags-cipher", "--multi-cipher"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, MultiCipherInvalidArg)
{
    const std::vector<std::string> cmdLine{
        "mpags-cipher", "--multi-cipher", "a"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, MultiCipherMismatchedArgs)
{
    const std::vector<std::string> cmdLine{
        "mpags-cipher", "--multi-cipher", "2", "-c", "caesar", "-k", "23"};

    EXPECT_THROW(processCommandLine(cmdLine), std::runtime_error);
}

TEST(CommandLine, MultiCipherMatchedArgs)
{
    const std::vector<std::string> cmdLine{
        "mpags-cipher",
        "--multi-cipher",
        "2",
        "-c",
        "caesar",
        "-k",
        "23",
        "-c",
        "playfair",
        "-k",
        "playfairexample"};

    ProgramSettings settings{processCommandLine(cmdLine)};

    EXPECT_EQ(settings.cipherType.size(), 2);
    EXPECT_EQ(settings.cipherType[0], CipherType::Caesar);
    EXPECT_EQ(settings.cipherType[1], CipherType::Playfair);

    EXPECT_EQ(settings.cipherKey.size(), 2);
    EXPECT_EQ(settings.cipherKey[0], "23");
    EXPECT_EQ(settings.cipherKey[1], "playfairexample");
}