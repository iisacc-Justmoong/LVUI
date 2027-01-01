# Windows 검증

Windows에서도 C++23 AOT와 언어 검사를 동일하게 실행한다. Avatar는 기본 경로에서
LVUI 자체 구현으로 생성되어야 하며, 프레임워크 옵션 없이도 성공해야 한다.
생성 코드에서 LVRS 헤더와 타입이 없는지 별도로 검사한다. 실제 Windows에서의
설치·화면·접근성 검증은 컴파일 검증과 구분해 기록한다.

예약어 조사 검사의 임시 소스는 UTF-8과 LF로 작성한 뒤 명시적으로 CRLF로 변환한다.
Windows 텍스트 출력의 자동 CRLF 변환과 테스트의 바이트 변환이 중첩되어 CR이
중복되는 fixture 오류를 방지한다. 실제 내용 변경과 조사 스냅샷의 drift 검사는
유지한다. LVRS 원본을 갱신하면 `tools/update_lvrs_keywords.py --lvrs-root ../LVRS`로
조사 문서와 스냅샷을 재생성한 뒤 `--check`로 다시 검증한다.
생성 문서·목록·헤더는 UTF-8/LF 바이트로 저장하며 내용이 같은 파일의 수정 시각은
보존한다. 생성 결과의 실제 바이트와 수정 시각을 회귀 검사한다.

전체 구성·빌드·CTest 출력은 `build/`에 저장한다. 공통 Windows 빌드 환경과
검증 명령은 Workspace의 `SDK/Windows/README.md`를 기준으로 한다.
컴파일 성공과 실제 테스트·설치 성공을 각각 기록한다.

## Windows 헤더를 먼저 포함하는 소비자

Windows SDK의 함수형 `min`과 `max` 매크로가 정의된 상태에서 `NativeValues.h`와 `SceneWindowSet.h`를 포함할 수 있다. 실수 대입 범위와 창 세대 번호 상한을 검사하는 두 곳은 `(std::numeric_limits<T>::max)()`와 같이 함수명을 괄호로 감싸며, 기존 한계값과 오류 처리를 바꾸지 않는다. 소비자의 매크로를 해제하거나 새로 정의하지 않는다.

MSVC에서는 `LVUIWindowsHeaderMacros` 개체 대상을 빌드한다. 이 대상은 Windows 헤더 뒤에 두 공개 헤더를 포함하고 두 매크로가 보존되는지 확인한다. `LVUI.WindowsHeaderMacros.Source`는 소스에서 노출된 호출을 탐지하며 `LVUI.SceneWindowSet`은 창의 소유권과 닫기 동작을 검사한다.

## 생성된 뷰와 Windows RPC의 small 매크로

Windows SDK의 RPC 헤더가 정의한 `small` 매크로는 LVUI 헤더를 읽은 뒤 다시 활성화될 수 있다. `Slider(size: .small)` 등에서 생성된 C++에 `::small`이 들어가면 MSVC가 열거형 멤버를 형식 이름으로 해석할 수 있다. Windows에서만 모든 의존 헤더를 포함한 다음 생성된 선언 앞에서 매크로를 저장하고 해제한다. 생성된 네임스페이스가 끝나면 이전 상태를 복원한다. 일반 출력과 `view_factory_only` 출력에 같은 규칙을 적용한다.

`LVUI.OwnedSlider.Codegen`은 두 출력 형식에서 마지막 헤더 뒤에 매크로 보존 구간이 시작되고 열거형 참조와 네임스페이스 전체를 감싼 뒤 복원되는지 검사한다. Windows 소비자 검사는 설치한 `lvui-compile`로 뷰를 다시 생성한 다음 Win32 헤더가 포함되는 실제 번역 단위를 MSVC로 빌드한다. 생성된 헤더를 수동으로 수정하지 않는다.

---
수정: Codex (GPT-6) · 2027-01-01 10:25 KST · MSVC에서 숫자 변환 및 창 세대 번호의 상한 확인과 공개 헤더의 매크로 보존 시험을 기록한다.
수정: Codex (GPT-6) · 2027-01-01 11:24 KST · Windows RPC small 매크로에 대한 LVUI 생성 코드의 보호 범위 및 두 출력 형식의 검사를 기록한다.

## 작성·변경 기록

- 변경: Codex | 2027-01-01T10:25:20+09:00 | MSVC에서 숫자 변환 및 창 세대 번호의 상한 확인과 공개 헤더의 매크로 보존 시험을 기록한다.
- 변경: Codex | 2027-01-01T11:24:01+09:00 | Windows RPC small 매크로에 대한 LVUI 생성 코드의 보호 범위 및 두 출력 형식의 검사를 기록한다.
