add_library(
  BusinessLogic
  STATIC
  "FinanceRepository.cpp" "FinanceRepository.h"
)

target_link_libraries(BusinessLogic PUBLIC DataAccess)
