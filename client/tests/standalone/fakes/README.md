Minimal stand-ins for the real classes, so the REAL smartConnectController.cpp can be built and
driven by smartConnectStateTest.cpp without the whole application. Each fake mirrors only the
functions that SmartConnectController calls. If the real signatures change, the test stops compiling.
