#include "Logger.h"
#include "Logger.cpp"

int main()
{ 
    Logger &logger = Logger::get_instance("log.txt");

    logger.log("This is an example", Logger::ERROR);
    logger.log("This is another example", Logger::DEBUG);

    return 0;
}