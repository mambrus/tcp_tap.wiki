#include <stdio.h>

int main(void)
{
    char login_name[150];
    char password[150];

// By default stdin, stdout and stderr are open

    fprintf(stdout, "Login : ");
    if (NULL == fgets(login_name, sizeof(login_name), stdin)) {
        fprintf(stderr, "No login name\n");
        return 1;
    }

    fprintf(stdout, "Password : ");
    if (NULL == fgets(password, sizeof(password), stdin)) {
        fprintf(stderr, "No password\n");
        return 1;
    }

    fprintf(stdout, "Result :\n%s%s\n", login_name, password);

    return 0;
}

//------------------------------------------------------------------
#include <stdio.h>

int main(void)
{
    char login_name[150];
    char password[150];

// By default stdin, stdout and stderr are open

    fprintf(stdout, "Login : ");
    if (NULL == fgets(login_name, sizeof(login_name), stdin)) {
        fprintf(stderr, "No login name\n");
        return 1;
    }
// Flush standard input
    fseek(stdin, 0, SEEK_END);

    fprintf(stdout, "Password : ");
    if (NULL == fgets(password, sizeof(password), stdin)) {
        fprintf(stderr, "No password\n");
        return 1;
    }

    fprintf(stdout, "Result :\n%s%s\n", login_name, password);

    return 0;
}

//------------------------------------------------------------------

#define _XOPEN_SOURCE 600
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <errno.h>

int main(void)
{
    int fdm;
    int rc;

// Display /dev/pts
    system("ls -l /dev/pts");

    fdm = posix_openpt(O_RDWR);
    if (fdm < 0) {
        fprintf(stderr, "Error %d on posix_openpt()\n", errno);
        return 1;
    }

    rc = grantpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on grantpt()\n", errno);
        return 1;
    }

    rc = unlockpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on unlockpt()\n", errno);
        return 1;
    }
// Display the changes in /dev/pts
    system("ls -l /dev/pts");

    printf("The slave side is named : %s\n", ptsname(fdm));

    return 0;
}                               // main

//------------------------------------------------------------------

#define _XOPEN_SOURCE 600
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#define __USE_BSD
#include <termios.h>

int main(void)
{
    int fdm, fds, rc;
    char input[150];

    fdm = posix_openpt(O_RDWR);
    if (fdm < 0) {
        fprintf(stderr, "Error %d on posix_openpt()\n", errno);
        return 1;
    }

    rc = grantpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on grantpt()\n", errno);
        return 1;
    }

    rc = unlockpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on unlockpt()\n", errno);
        return 1;
    }
// Open the slave PTY
    fds = open(ptsname(fdm), O_RDWR);

// Creation of a child process
    if (fork()) {
        // Father

        // Close the slave side of the PTY
        close(fds);
        while (1) {
            // Operator's entry (standard input = terminal)
            write(1, "Input : ", sizeof("Input : "));
            rc = read(0, input, sizeof(input));
            if (rc > 0) {
                // Send the input to the child process through the PTY
                write(fdm, input, rc);

                // Get the child's answer through the PTY
                rc = read(fdm, input, sizeof(input) - 1);
                if (rc > 0) {
                    // Make the answer NUL terminated to display it as a string
                    input[rc] = '\0';

                    fprintf(stderr, "%s", input);
                } else {
                    break;
                }
            } else {
                break;
            }
        }                       // End while
    } else {
        struct termios slave_orig_term_settings;    // Saved terminal settings
        struct termios new_term_settings;   // Current terminal settings

        // Child

        // Close the master side of the PTY
        close(fdm);

        // Save the default parameters of the slave side of the PTY
        rc = tcgetattr(fds, &slave_orig_term_settings);

        // Set raw mode on the slave side of the PTY
        new_term_settings = slave_orig_term_settings;
        cfmakeraw(&new_term_settings);
        tcsetattr(fds, TCSANOW, &new_term_settings);

        // The slave side of the PTY becomes the standard input and outputs of the child process
        close(0);               // Close standard input (current terminal)
        close(1);               // Close standard output (current terminal)
        close(2);               // Close standard error (current terminal)

        dup(fds);               // PTY becomes standard input (0)
        dup(fds);               // PTY becomes standard output (1)
        dup(fds);               // PTY becomes standard error (2)

        while (1) {
            rc = read(fds, input, sizeof(input) - 1);

            if (rc > 0) {
                // Replace the terminating \n by a NUL to display it as a string
                input[rc - 1] = '\0';

                printf("Child received : '%s'\n", input);
            } else {
                break;
            }
        }                       // End while
    }

    return 0;
}                               // main

//------------------------------------------------------------------

#define _XOPEN_SOURCE 600
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#define __USE_BSD
#include <termios.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <string.h>

int main(int ac, char *av[])
{
    int fdm, fds;
    int rc;
    char input[150];

// Check arguments
    if (ac <= 1) {
        fprintf(stderr, "Usage: %s program_name [parameters]\n", av[0]);
        exit(1);
    }

    fdm = posix_openpt(O_RDWR);
    if (fdm < 0) {
        fprintf(stderr, "Error %d on posix_openpt()\n", errno);
        return 1;
    }

    rc = grantpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on grantpt()\n", errno);
        return 1;
    }

    rc = unlockpt(fdm);
    if (rc != 0) {
        fprintf(stderr, "Error %d on unlockpt()\n", errno);
        return 1;
    }
// Open the slave side ot the PTY
    fds = open(ptsname(fdm), O_RDWR);

// Create the child process
    if (fork()) {
        fd_set fd_in;

        // FATHER

        // Close the slave side of the PTY
        close(fds);

        while (1) {
            // Wait for data from standard input and master side of PTY
            FD_ZERO(&fd_in);
            FD_SET(0, &fd_in);
            FD_SET(fdm, &fd_in);

            rc = select(fdm + 1, &fd_in, NULL, NULL, NULL);
            switch (rc) {
                case -1:
                    fprintf(stderr, "Error %d on select()\n", errno);
                    exit(1);

                default:
                    {
                        // If data on standard input
                        if (FD_ISSET(0, &fd_in)) {
                            rc = read(0, input, sizeof(input));
                            if (rc > 0) {
                                // Send data on the master side of PTY
                                write(fdm, input, rc);
                            } else {
                                if (rc < 0) {
                                    fprintf(stderr,
                                            "Error %d on read standard input\n",
                                            errno);
                                    exit(1);
                                }
                            }
                        }
                        // If data on master side of PTY
                        if (FD_ISSET(fdm, &fd_in)) {
                            rc = read(fdm, input, sizeof(input));
                            if (rc > 0) {
                                // Send data on standard output
                                write(1, input, rc);
                            } else {
                                if (rc < 0) {
                                    fprintf(stderr,
                                            "Error %d on read master PTY\n",
                                            errno);
                                    exit(1);
                                }
                            }
                        }
                    }
            }                   // End switch
        }                       // End while
    } else {
        struct termios slave_orig_term_settings;    // Saved terminal settings
        struct termios new_term_settings;   // Current terminal settings

        // CHILD

        // Close the master side of the PTY
        close(fdm);

        // Save the defaults parameters of the slave side of the PTY
        rc = tcgetattr(fds, &slave_orig_term_settings);

        // Set RAW mode on slave side of PTY
        new_term_settings = slave_orig_term_settings;
        cfmakeraw(&new_term_settings);
        tcsetattr(fds, TCSANOW, &new_term_settings);

        // The slave side of the PTY becomes the standard input and outputs of the child process
        close(0);               // Close standard input (current terminal)
        close(1);               // Close standard output (current terminal)
        close(2);               // Close standard error (current terminal)

        dup(fds);               // PTY becomes standard input (0)
        dup(fds);               // PTY becomes standard output (1)
        dup(fds);               // PTY becomes standard error (2)

        // Now the original file descriptor is useless
        close(fds);

        // Make the current process a new session leader
        setsid();

        // As the child is a session leader, set the controlling terminal to be the slave side of the PTY
        // (Mandatory for programs like the shell to make them manage correctly their outputs)
        ioctl(0, TIOCSCTTY, 1);

        // Execution of the program
        {
            char **child_av;
            int i;

            // Build the command line
            child_av = (char **)malloc(ac * sizeof(char *));
            for (i = 1; i < ac; i++) {
                child_av[i - 1] = strdup(av[i]);
            }
            child_av[i - 1] = NULL;
            rc = execvp(child_av[0], child_av);
        }

        // if Error...
        return 1;
    }

    return 0;
}                               // main


//------------------------------------------------------------------


