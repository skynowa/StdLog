/**
 * \file  StdLog_Test.cpp
 * \brief
 */


#include <iomanip>
#include <iostream>
#include <sstream>
#include "StdLog.h"

using namespace stdlog;
//-------------------------------------------------------------------------------------------------
class CoreTraceLog final :
	public Log
{
public:
	CoreTraceLog() :
		Log("Core", Log::Level::Trace, " ")
	{
	}
};
//-------------------------------------------------------------------------------------------------
STD_LOG_TRACE(TestLog, "AppTest");
//-------------------------------------------------------------------------------------------------
int main(int, char **)
{
	// Formatting applies only to this log and must not add fields or consume width.
	{
		std::ostringstream output;
		std::streambuf *previous = std::cout.rdbuf(output.rdbuf());

		Log() << std::hex << 16 << std::dec << 16 << std::boolalpha << true
			<< std::fixed << std::setprecision(2) << 1.5 << std::setfill('0') << std::setw(4) << 7
			<< std::hex;
		Log() << 16 << true << 1.5;
		std::cout << 16 << ' ' << true << ' ' << 1.5;
		std::cout.rdbuf(previous);

		const std::string result = output.str();
		if (result.find("|10|16|true|1.50|0007\n") == std::string::npos ||
			!result.ends_with("|16|1|1.5\n16 1 1.5")) {
			std::cerr << "Formatting isolation failed\n" << result << std::endl;
			return EXIT_FAILURE;
		}
	}

	// CoreTraceLog
	{
		CoreTraceLog() << "Title #1" << "Long message" << 111.0;
		CoreTraceLog() << "Title #2" << "Long message" << 222.0;
		CoreTraceLog() << "Title #3" << "Long message" << 333.0 << std::endl;
	}

	// TestLog
	{
		TestLog() << "Test #1" << "Test message" << 111.0;
		TestLog() << "Test #2" << "Test message" << 222.0;
		TestLog() << "Test #3" << "Test message" << 333.0 << std::endl;
		TestLog() << "Test multiline #1" << std::endl << "Test multiline #2";
	}

	std::cout << std::endl;

    return EXIT_SUCCESS;
}
//-------------------------------------------------------------------------------------------------


#if OUTPUT



#endif
