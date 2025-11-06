cmake_minimum_required(VERSION 3.10)
project(gnu_gettext_example C)

# ====================================================================
# 主程序和基础构建
# ====================================================================
add_executable(main src/main.c)

# ====================================================================
# 1. 查找 gettext 工具 (REQUIRED)
# ====================================================================
find_program(XGETTEXT xgettext REQUIRED)
find_program(MSGINIT msginit REQUIRED)
find_program(MSGMERGE msgmerge REQUIRED)
find_program(MSGFMT msgfmt REQUIRED)

# ====================================================================
# 2. 配置
# ====================================================================
set(LINGUAS "zh_CN.UTF-8" "ru" "ja" CACHE STRING "List of languages to support")
set(TEXT_DOMAIN "lang")

# 收集源码文件
file(GLOB_RECURSE SRC_FILES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "src/*.c")
if(NOT SRC_FILES)
  message(FATAL_ERROR "No source files found under ${CMAKE_CURRENT_SOURCE_DIR}/src")
endif()

# 转换为源码绝对路径列表
set(SRC_FILES_ABSOLUTE)
foreach(f ${SRC_FILES})
  list(APPEND SRC_FILES_ABSOLUTE "${CMAKE_CURRENT_SOURCE_DIR}/${f}")
endforeach()

# ====================================================================
# 3. 路径配置 (全部放到构建目录)
# ====================================================================
set(GEN_DIR "${CMAKE_BINARY_DIR}/i18n")
set(POT_FILE "${GEN_DIR}/${TEXT_DOMAIN}.pot")
set(PO_DIR "${GEN_DIR}/po")
set(LOCALE_DIR "${GEN_DIR}/locale")

message(STATUS "Supported languages: ${LINGUAS}")
message(STATUS "Generated POT: ${POT_FILE}")
message(STATUS "PO DIR: ${PO_DIR}")
message(STATUS "Locale DIR: ${LOCALE_DIR}")

# ====================================================================
# 4. 国际化阶段
# ====================================================================

# 创建 .pot
add_custom_target(i18n-extract-pot 
  COMMENT "Extracting translatable strings -> ${POT_FILE}"
  COMMAND ${CMAKE_COMMAND} -E make_directory ${GEN_DIR}
  COMMAND ${XGETTEXT} --from-code=UTF-8 --output=${POT_FILE} --no-location -k_ ${SRC_FILES_ABSOLUTE}
  COMMAND sed -i "s/charset=CHARSET/charset=UTF-8/" ${POT_FILE}
  DEPENDS ${SRC_FILES_ABSOLUTE}
)

foreach(lang ${LINGUAS})
  set(PO_FILE "${PO_DIR}/${lang}.po")
  set(MO_PATH "${LOCALE_DIR}/${lang}/LC_MESSAGES")
  set(MO_FILE "${MO_PATH}/${TEXT_DOMAIN}.mo")

  add_custom_target(i18n-translations-${lang}
      COMMAND ${CMAKE_COMMAND} -E make_directory ${PO_DIR}

      # 初始化 .po（如果不存在）
      COMMAND sh -c "if [ ! -f \"${PO_FILE}\" ]; then echo \"Initializing ${PO_FILE}\"; ${MSGINIT} --input=${POT_FILE} --output-file=${PO_FILE} --locale=${lang} --no-translator; fi"

      # 合并 .pot → .po（如果存在）
      COMMAND sh -c "if [ -f \"${PO_FILE}\" ]; then echo \"Merging ${POT_FILE} -> ${PO_FILE}\"; ${MSGMERGE} --update --backup=none ${PO_FILE} ${POT_FILE} || true; fi"

      # 编译 .mo
      COMMAND ${CMAKE_COMMAND} -E make_directory ${MO_PATH}
      COMMAND sh -c "echo \"Compiling ${PO_FILE} -> ${MO_FILE}\"; ${MSGFMT} --output-file=${MO_FILE} ${PO_FILE}"

      VERBATIM
  )

  add_dependencies(i18n-translations-${lang} i18n-extract-pot)
endforeach()