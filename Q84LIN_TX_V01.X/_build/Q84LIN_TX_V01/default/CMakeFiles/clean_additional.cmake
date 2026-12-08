# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.cmf"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.hex"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.hxl"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.mum"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.o"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.sdb"
  "D:\\yiming\\04github\\Q84LIN_TX\\Q84LIN_TX_V01.X\\out\\Q84LIN_TX_V01\\default.sym"
  )
endif()
