
#include "fileSystem.h"

#include <fstream>
#include <iostream>
#include <vector>

FileSystem::FileSystem(const std::string fileName)
{
    m_fileName = fileName;
}

FileSystem::~FileSystem()
{
    if(m_fileStream.is_open())
    {
        m_fileStream.close();
    }
}

bool FileSystem::writeToFile(const std::string & data, size_t data_len)
{
    bool res = false;

    m_fileStream = std::fstream(m_fileName, std::ios::out | std::ios::binary | std::ios::trunc);

    if(!m_fileStream.is_open())
    {
        std::cout << "Unable to open file :: " << m_fileName << " in write mode" << std::endl;
    } 
    else
    {
        m_fileStream.write(data.c_str(), data_len);
        res = true;

        m_fileStream.close();
    }
    return res;
}

bool FileSystem::readFromFile(std::string & data, size_t & data_len)
{
    bool res = false;

    m_fileStream = std::fstream(m_fileName, std::ios::in | std::ios::binary);

    if(!m_fileStream.is_open())
    {
        std::cout << "Unable to open file " << m_fileName << " in read mode" << std::endl;
    }
    else
    {
        m_fileStream.seekg(0, m_fileStream.end);
        size_t totalBytes = m_fileStream.tellg();
        m_fileStream.seekg(0, m_fileStream.beg);

        std::vector<char> buffer(totalBytes, 0);

        m_fileStream.read(buffer.data(), totalBytes);

        if(totalBytes != m_fileStream.gcount())
        {
            std::cout << "unable to read whole data from file '" << m_fileName << "', read only " << m_fileStream.gcount() << std::endl;
        }
        else
        {    
            data = buffer.data();
            data_len = totalBytes;
            res = true;
        }

        m_fileStream.close();
    }

    return res;
}

bool FileSystem::fileExists()
{
    bool res = false;

    if(m_fileStream.good())
    {
        res = true;
    }

    return res;
}