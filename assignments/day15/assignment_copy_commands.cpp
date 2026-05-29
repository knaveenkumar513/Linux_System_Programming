#include <iostream>
#include <fcntl.h>   // for open()
#include <unistd.h>  // for read(), write(), close()

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cout << "Usage: " << argv[0] << " <source_file> <destination_file>\n";
        return 1;
    }

    int src = open(argv[1], O_RDONLY);
    if (src < 0)
    {
        cout << "Error opening source file\n";
        return 1;
    }

    int dest = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest < 0)
    {
        cout << "Error creating destination file\n";
        close(src);
        return 1;
    }

    char buffer[1024];
    int bytesRead;

    while ((bytesRead = read(src, buffer, sizeof(buffer))) > 0)
    {
        write(dest, buffer, bytesRead);
    }

    cout << "File copied successfully\n";

    close(src);
    close(dest);

    return 0;
}