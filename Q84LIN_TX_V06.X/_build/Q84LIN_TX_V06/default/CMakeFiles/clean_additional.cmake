# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.cmf"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.hex"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.hxl"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.mum"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.o"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.sdb"
  "D:\\yiming\\00work\\Q84LIN_TX_V06.X\\out\\Q84LIN_TX_V06\\default.sym"
  )
endif()
