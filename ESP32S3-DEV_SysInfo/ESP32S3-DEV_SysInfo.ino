#include <esp_flash.h>
#include <esp_psram.h> // PSRAM 상태 확인용 API

void setup() {
  Serial.begin(115200);
  while(!Serial); 
  delay(1000);

  Serial.println("\n==========================================");
  Serial.println("ESP32-S3 하드웨어 최종 진단 보고서");
  Serial.println("==========================================");

  // 1. Flash 정보
  uint32_t flash_size = ESP.getFlashChipSize();
  FlashMode_t f_mode = ESP.getFlashChipMode();
  String fModeStr = (f_mode == FM_QIO) ? "QIO" : (f_mode == FM_DIO) ? "DIO" : "Other";

  Serial.printf("[Flash] 전체 크기: %.2f MB\n", (float)flash_size / (1024 * 1024));
  Serial.printf("[Flash] 동작 모드: %s / 속도: %d MHz\n", fModeStr.c_str(), ESP.getFlashChipSpeed() / 1000000);
  Serial.println("------------------------------------------");

  // 2. PSRAM 정보 및 동작 모드 확인
  if (psramInit()) {
    size_t total_psram = ESP.getPsramSize();
    Serial.printf("[PSRAM] 전체 크기: %.2f MB\n", (float)total_psram / (1024 * 1024));

    // PSRAM 동작 모드 확인 (API 사용)
    // PSRAM_VADDR_MODE_NORMAL 등을 반환하며, 
    // 실제 연결 모드는 아래의 열거형 체크가 가장 정확합니다.
    #if CONFIG_SPIRAM_MODE_OCT
      Serial.println("[PSRAM] 연결 방식: Octal SPI (OPI) - 8선");
    #elif CONFIG_SPIRAM_MODE_QUAD
      Serial.println("[PSRAM] 연결 방식: Quad SPI (QSPI) - 4선");
    #else
      // 런타임에 용량으로 추정 (S3에서는 용량과 모드가 거의 일치함)
      if (total_psram > 2 * 1024 * 1024) {
        Serial.println("[PSRAM] 연결 방식: Octal SPI (OPI) 추정");
      } else {
        Serial.println("[PSRAM] 연결 방식: Quad SPI (QSPI) 추정");
      }
    #endif

    Serial.printf("[PSRAM] 가용 메모리: %u bytes\n", ESP.getFreePsram());
  } else {
    Serial.println("[PSRAM] 인식 실패: 설정을 확인하세요.");
  }
  
  Serial.println("==========================================\n");
}

void loop() {}