


REM ###########  SOURCE ################

cd  .\Source
del *.tmh

..\TraceWpp\TRACEWPP -cfgdir:..\TraceWpp -ext:.HPP.hpp -scan:..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

REM ###########  SOURCE_ATLMFC ################

cd  ..\SOURCE_ATLMFC
del *.tmh

..\TraceWpp\TRACEWPP -cfgdir:..\TraceWpp -ext:.HPP.hpp -scan:..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

REM ###########  SOURCE_DMP ################

cd ..\Source_DMP
del *.tmh

..\TraceWpp\TRACEWPP -cfgdir:..\TraceWpp -ext:.HPP.hpp -scan:..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd Cache
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp


cd ..\WorkManager
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd ..\Workers
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd ..\Config
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd ..\IDManager
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd ..\CDR
del *.tmh

..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp



REM ###########  SOURCE_UTILS ################

cd  ..\..\SOURCE_Utils\Files
del *.tmh
..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd  ..\Threads
del *.tmh
..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp

cd  ..\OLEDB
del *.tmh
..\..\TraceWpp\TRACEWPP -cfgdir:..\..\TraceWpp -ext:.HPP.hpp -scan:..\..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp


REM ###########  SOURCE_XML ################

cd  ..\..\SOURCE_XML
del *.tmh
..\TraceWpp\TRACEWPP -cfgdir:..\TraceWpp -ext:.HPP.hpp -scan:..\FrameworkWPPConfig.h -preserveext:.HPP.hpp *.hpp


cd ..

pause 0