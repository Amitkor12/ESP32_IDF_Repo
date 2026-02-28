# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/amit/esp/v5.2.3/esp-idf/components/bootloader/subproject"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/tmp"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/src/bootloader-stamp"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/src"
  "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/amit/ESP_IDF_projects/ESP_iot/EPS_iot_sta_http/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
