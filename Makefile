CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.

SOURCES = main/main.c \
          common/common.c \
          citizen/citizen.c \
          billing/billing.c \
          transport/transport.c \
          complaints/complaints.c \
          parking/parking.c \
          traffic/traffic.c \
          services/services.c \
          statistics/statistics.c

smartcity.exe: $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o smartcity.exe

clean:
	del /q smartcity.exe 2>NUL

run: smartcity.exe
	.\smartcity.exe
