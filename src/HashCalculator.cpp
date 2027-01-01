
#include "HashCalculator.h"

#include <openssl/evp.h>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

using namespace std;

void calculateHashes(vector<FileInfo>& files)
{
    const size_t bufferSize = 8192;
    vector<unsigned char> buffer(bufferSize);

    for (auto& file : files)
    {
        ifstream inputFile(file.path, ios::binary);

        if (!inputFile)
        {
            file.hash = "Unable to read file";
            continue;
        }

        EVP_MD_CTX* context = EVP_MD_CTX_new();

        if (context == nullptr)
        {
            file.hash = "Hash calculation failed";
            continue;
        }

        bool success = EVP_DigestInit_ex(
            context, EVP_sha256(), nullptr
        ) == 1;

        while (success && inputFile)
        {
            inputFile.read(
                reinterpret_cast<char*>(buffer.data()),
                static_cast<streamsize>(buffer.size())
            );

            streamsize bytesRead = inputFile.gcount();

            if (bytesRead > 0)
            {
                success = EVP_DigestUpdate(
                    context,
                    buffer.data(),
                    static_cast<size_t>(bytesRead)
                ) == 1;
            }
        }

        if (inputFile.bad())
        {
            success = false;
        }

        unsigned char hashValue[EVP_MAX_MD_SIZE];
        unsigned int hashLength = 0;

        if (success)
        {
            success = EVP_DigestFinal_ex(
                context, hashValue, &hashLength
            ) == 1;
        }

        EVP_MD_CTX_free(context);

        if (!success)
        {
            file.hash = "Hash calculation failed";
            continue;
        }

        stringstream hashStream;

        hashStream << hex << setfill('0');

        for (unsigned int i = 0; i < hashLength; i++)
        {
            hashStream << setw(2)
                       << static_cast<unsigned int>(hashValue[i]);
        }

        file.hash = hashStream.str();
    }
}

