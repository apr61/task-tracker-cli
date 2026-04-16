
#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include <string>
#include <fstream>

class FileSystem
{
public:
    FileSystem(const std::string fileName);
    ~FileSystem();

    bool writeToFile(const std::string & data, size_t data_len);
    bool readFromFile(std::string & data, size_t & data_len);
    bool fileExists();

private:
    std::fstream m_fileStream;
    std::string m_fileName;
};

#endif