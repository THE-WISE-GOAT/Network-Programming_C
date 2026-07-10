#include <syslog.h>
#include <unistd.h>
int main(){
	setlogmask (LOG_UPTO (LOG_NOTICE));

	openlog ("syslogdemo", LOG_CONS | LOG_PID | LOG_NDELAY, LOG_LOCAL1);

	syslog (LOG_NOTICE, "Program started by User %d", getuid ());
	syslog (LOG_INFO, "A tree falls in a forest");

	closelog ();
}