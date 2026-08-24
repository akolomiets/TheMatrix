# Make

COMPIL= C:\Prg\BC31


ROOT   = .
INSTALL= ROOT
SOURSE = ROOT
TMP    = ROOT


BCC    = "$(COMPIL)\bin\bcc.exe"
LINK   = "$(COMPIL)\bin\rlink.exe"
INCLUDE= "$(COMPIL)\Include"
LIB    = "$(COMPIL)\Lib"
FLAGS  = -O1 -ml

SRC=  args.cpp \
      gradient.cpp \
      logo.cpp \
      matrix.cpp

OBJS= args.obj \
      gradient.obj \
      logo.obj \
      matrix.obj

.cpp.obj:
   $(BCC) -c -I$(INCLUDE) {$< }

setup: cp tl clean

cp: $(SRC)
   $(BCC) -I$(INCLUDE) {$< }

tl:

clean:
  -@del $(TMP)\*.obj
