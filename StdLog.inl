/**
 * \file  StdLog.inl
 * \brief Logs, using C library and STL
 */


namespace stdlog
{

//-------------------------------------------------------------------------------------------------
inline
Log::Log(
	const std::string &a_appName,
	const Level        a_level,
	const std::string &a_delimiter
) :
	_appName  (a_appName),
	_level    (a_level),
	_delimiter(a_delimiter)
{
}
//-------------------------------------------------------------------------------------------------
inline
Log::Log() :
	Log("App", Level::Trace, "|")
{
}
//-------------------------------------------------------------------------------------------------
inline
Log::~Log()
{
	_output << std::endl;
}
//-------------------------------------------------------------------------------------------------


/**************************************************************************************************
*    operators
*
**************************************************************************************************/

//-------------------------------------------------------------------------------------------------
template<typename T>
inline Log &
Log::operator << (
	const T &a_value
)
{
	using value_t = std::decay_t<T>;

	if constexpr (
		std::is_same_v<value_t, std::ios_base &(*)(std::ios_base &)> ||
		std::is_same_v<value_t, decltype(std::setw(0))> ||
		std::is_same_v<value_t, decltype(std::setfill(' '))> ||
		std::is_same_v<value_t, decltype(std::setprecision(0))> ||
		std::is_same_v<value_t, decltype(std::setbase(0))> ||
		std::is_same_v<value_t, decltype(std::setiosflags(std::ios_base::dec))> ||
		std::is_same_v<value_t, decltype(std::resetiosflags(std::ios_base::dec))>)
	{
		_output << a_value;
		return *this;
	}

	if (_isBol) {
		_isBol = false;

		const std::string &module   = "[" + _modulePath() + "]";
		const std::string &app      = !_appName.empty() ? "[" + _appName + "]" : "";
		const std::string &dateTime = _currentDateTime();
		const std::string &level    = _levelString(_level);

		std::ostream header( _output.rdbuf() );
		header
			<< module   << _delimiter
			<< app      << (!_appName.empty() ? _delimiter : "")
			<< dateTime << _delimiter
			<< level;
	}

	// Unformatted output preserves std::setw for the value.
	_output.write(_delimiter.data(), static_cast<std::streamsize>(_delimiter.size()));

#if QT_VERSION
	if constexpr (std::is_same_v<T, QString>) {
		_output << a_value.toStdString();
	} else {
#endif
		_output << a_value;
#if QT_VERSION
	}
#endif

	return *this;
}
//-------------------------------------------------------------------------------------------------
inline Log &
Log::operator << (
	std::ostream &(*a_manipulator)(std::ostream &)
)
{
	_output << a_manipulator;

	if (a_manipulator == static_cast<std::ostream &(*)(std::ostream &)>(std::endl)) {
		_isBol = true;
	}

	return *this;
}
//-------------------------------------------------------------------------------------------------


/**************************************************************************************************
*    private
*
**************************************************************************************************/

//-------------------------------------------------------------------------------------------------
inline std::string
Log::_levelString(
    const Level a_level
) const
{
	switch (a_level) {
	case Level::Off:     return "🔇";
	case Level::Trace:   return "🔍";
	case Level::Debug:   return "🐛";
	case Level::Info:    return "ℹ️";
	case Level::Warning: return "⚠️";
	case Level::Error:   return "❌";
	case Level::Fatal:   return "💀";
	}

	return {};
}
//-------------------------------------------------------------------------------------------------
inline std::string
Log::_currentDateTime() const
{
    std::string sRv;

    constexpr std::size_t buffSize           {80};
    char                  buff[buffSize + 1] {};

    const time_t timeNow = std::time(nullptr);

    const std::tm *timeLocal = std::localtime(&timeNow);
    if (timeLocal == nullptr) {
        return {};
    }

    size_t uiRv = std::strftime(buff, buffSize, "%Y-%m-%d.%X", timeLocal);
    if (uiRv == 0) {
        return {};
    }

    sRv.assign(&buff[0], uiRv);

    return sRv;
}
//-------------------------------------------------------------------------------------------------
inline std::string
Log::_modulePath() const
{
    std::string sRv;

#if   defined(_WIN32)
    sRv.resize(MAX_PATH);

    DWORD stored = ::GetModuleFileName(nullptr, &sRv.at(0), static_cast<DWORD>( sRv.size() ));
    if (stored == 0UL) {
        return "<unknown>";
    }

    sRv.resize(stored);
#elif defined(__linux__)
	const std::string procFile = "/proc/" + std::to_string(::getpid()) + "/exe";

	ssize_t     readed {- 1};
	std::string filePath(PATH_MAX, '\0');

	for ( ; ; ) {
		readed = ::readlink(procFile.c_str(), &filePath.at(0), filePath.size());
		if (readed == - 1) {
			return "<unknown>";
		}

		if (filePath.size() > static_cast<size_t>(readed)) {
			break;
		}

		filePath.resize(filePath.size() * 2);
	}

	filePath.resize( static_cast<size_t>(readed) );

	sRv.assign(
		std::find(filePath.crbegin(), filePath.crend(), '/').base(),
		filePath.cend());
#elif defined(__FreeBSD__)
    constexpr u_int mibSize            {4};
    int             mib[mibSize]       {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, - 1};
    char            buff[PATH_MAX + 1] {};
    std::size_t     buffSize           {sizeof(buff) - 1};

    int iRv = ::sysctl(mib, mibSize, buff, &buffSize, nullptr, 0U);
    if (iRv == - 1) {
        return "<unknown>";
    }

    sRv.assign(buff);
#elif defined(__APPLE__)
    constexpr auto buffSize = static_cast<std::uint32_t>(PATH_MAX);
	std::string buff(buffSize + 1, {});

	int iRv = ::_NSGetExecutablePath(&buff[0], &buffSize);
	if (iRv != 0) {
		buff.resize(buffSize);

		iRv = ::_NSGetExecutablePath(&buff[0], &buffSize);
		if (iRv != 0) {
			return "<unknown>";
		}
	}

	sRv = buff.c_str();	// Trim '\0'
#else
    sRv = "<unknown>";
#endif

    return sRv;
}
//-------------------------------------------------------------------------------------------------

} // stdlog
