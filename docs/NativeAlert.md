# LVUI 독립 경고창

복합 경고창의 기본 primary 액션은 정적 또는 반응형
[창 강조색](NativeWindow.md)을 따르며 `primaryColor`를 명시하면 그 값을 사용한다.
열린 상태에서 창 색상을 바꾸어도 액션과 포커스를 유지한다.

`LVUI/Alert.h`는 경고창의 콘텐츠·액션·색상 입력 값을 관리한다. 상태와 기하는
`iiGUI/AlertModel.h`의 독립 모델이 계산한다. 제목과 설명 높이는 글꼴 서비스를 가진 호스트가 측정하여 전달한다.
기본 선호 폭은 256px이고 기본 최소 폭은 0px이다. `preferredWidth`로 더 작은 폭도
지정할 수 있다. 명시한 `minWidth`와 `maxWidth`를 적용한 뒤 창의 좌우 24px을 제외한 폭으로 제한한다.
높이는 줄바꿈을 다시 계산한 뒤 창의 위아래 24px을 제외한 영역에 맞춘다.
내용이 넘치면 버튼까지 카드 안에서 스크롤하며 내용이 줄면 스크롤 범위도 줄어든다.
카드 반경은 12px이며 Popover와 같은 `Panel/surfaceSolid` 배경을 사용한다.
제목은 Header 17px, 본문은 Body 13px이다. 본문 길이와 실제 글꼴 측정에 따라 높이가 달라진다.

액션 개수가 자동이면 세 번째 또는 두 번째 문구의 존재에 따라 세 개 또는 두 개를
표시하고, 그 외에는 한 개를 표시한다. 비어 있는 표시 문구는 `Button`이다. 한 개는
단독, 두 개는 보조·기본 순서로 가로 배치한다. 세 개는 기본·보조·추가 순서로 세로 배치한다.
버튼 높이는 32px, 간격과 반경은 8px이며 좌우 및 하단 여백은 12px이다.
세 개 액션의 보조 문구는 기본적으로 파기 동작을 표시하는 빨간색이다.
앱은 각 액션의 활성 상태, 파기 동작 여부, 콜백과 닫기 정책을 지정할 수 있다.

`layout()`은 뷰포트 기준 중앙 프레임과 프레임 내부 좌표를 계산하고,
`layout_for_width()`는 이미 호스트가 할당한 폭을 사용한다. 유효하지 않은 설정은
이전 값을 유지한다.

`iiGUI/NativeAlertView.h`의 `AlertView`와 정책 기반 `BasicNativeAlert`가 팝업 트리,
입력, 글꼴 측정과 수명을 소유한다. `LVUI/NativeAlert.h`는 디자인 토큰, 아이콘 선택과 콜백을 연결하는 독립
정책과 바인딩이다. 앱이 iiGUI 모델·호스트·표현기와 디코더를 명시적으로 조합하며
바인딩은 iiSDKCore 외 SDK를 직접 참조하지 않는다.
제목과 설명은 할당된 폭과 전달된 글꼴·줄 높이로 줄바꿈하여 카드 높이를 결정한다. 크기 변경 시 내용을
다시 측정하고, 그릴 수 없는 후보 설정은 이전 화면으로 되돌린다. 버튼은 닫힌 동안에도
유지하며 액션은 자동으로 창을 닫지 않는다. 메서드가 창을 닫거나 다시 열면 이전
열림의 후속 클릭을 전달하지 않는다. 취소는 닫힘 이후에 알리며 새로 열린 창에 오래된
취소가 전달되지 않도록 호스트의 팝업 세대를 확인한다.

```lvui
import vm DialogBackend
Window {
    Alert(id: "confirmation", title: vm.title, message: vm.message,
          buttonCount: 2, primaryText: "Apply", secondaryText: "Cancel",
          motionEnabled: false, button1Method: vm.apply,
          onPrimaryClicked: vm.applied, onDismissed: vm.dismissed)
}
```

`button1Method/2Method/3Method`는 인자 없는 메서드 또는
`const lvui::native::ButtonEventValue<Widget>&`를 받는 메서드이다. 해당 메서드가 먼저 실행되고
정상적으로 같은 창이 열린 상태를 유지하면 대응하는 클릭 콜백이 실행된다.
제목·액션·활성 상태·기본 폭·색상·모션 설정 등 지원되는 입력은 관측 가능한 값으로
갱신할 수 있다. `description`은 `message`의 별칭이고 `button1Text` 등은 액션 문구의
별칭이므로 각각 동시에 지정할 수 없다. `open`은 Bool 상수 또는 관측 가능한 Bool을
받으며 게시된 세대에서만 열리고 이후 값에 따라 정상적으로 열리거나 닫힌다. 내장 뷰와
콘텐츠 팩터리 안의 초기 개방도 지원한다. 직접 닫기·취소는 앱의 Bool을 자동으로
바꾸지 않는다. 앱은 필요에 따라 닫힘·취소 콜백에서 상태를 갱신한다.
[열림 바인딩](NativePopupOpen.md)의 오류와 수명 계약을 따른다.

## 앱 아이콘과 이미지 입력

이미지를 생략하면 창을 소유한 앱의 아이콘을 상단 중앙에 표시한다. macOS에서는
Dock 오버레이를 합성하기 전의 앱 아이콘, Windows에서는 실행 파일의 아이콘 리소스 1을 사용한다.
버튼 수를 바꿔도 아이콘은 바뀌지 않는다. 앱 아이콘을 제공하지 않는 호스트에서는
뷰모델이 이미지를 전달한다. 아이콘이 없거나 `showIcon: false`이면 44px 영역과 8px 간격을 함께 생략한다.

```lvui
import vm DialogBackend
Window {
    Alert(id: "close", title: "Save changes?", primaryText: "Save", secondaryText: "Cancel")
    Alert(id: "import", title: "Import files?", image: vm.appIcon, primaryText: "Import", secondaryText: "Cancel")
}
```

- `image`, `imageSource`, `appIconSource`, `iconSource`는 같은 입력의 별칭이다. 하나만 지정한다.
  `vm.appIcon`은 관측 가능한 `std::shared_ptr<const ii::gui::RasterImage>` 또는 이미지 주소이다.
  주소는 Image와 동일한 범위의 이미지 서비스나 명시한 `imageLoader`에서 해석한다.
  빈 문자열과 빈 래스터는 기본 이미지도 숨긴다. 선언한 이미지와 `iconName`을 함께 사용할 수 없다.
- C++에서는 `AlertInputValue<Image>::icon`으로 불변 이미지를 공유한다. 기본 이미지 사용 여부는
  `use_default_icon`으로 지정한다. 이름 기반 자산은 기존 `iconName`과 `iconResolver`를 사용한다.
- 그림은 원본 비율을 유지하며 배경판, 반전, 추가 안쪽 여백 없이 표시한다. `iconFrameSize`로 크기를 지정한다.
  기본 그림자는 켜져 있고 유리 효과는 꺼져 있다. 실제 창과 GPU는 자동 검사 대상에서 제외한다.

## 호스트 계약과 검증 범위

공유 `motion` 객체, 아이콘·그림자의
일부 세부 파라미터, 생성 후 앱 글꼴 변경의 자동 재측정 및 운영체제 접근성 검증도
아직 남아 있다. 헤드리스 검사는 실제 창이나 GPU를 실행하지 않는다.

`lvui::Alert` 계산 모델은 제거되었다. 독립 C++ 앱은 `ii::gui::AlertModel`을
사용하거나 기존 LVUI 입력을 조합할 때 `lvui::native::AlertModel`을 사용한다.
액션의 안쪽 여백·간격·높이와 둥근 반경 비율은 입력 메트릭으로 조정할 수 있으며
생성 코드는 공통 디자인 토큰에서 간격과 높이를 공급한다. 기본 액션 문구도
`fallback_action`으로 지정할 수 있다. iiGUI 모델과 LVUI 생성·호스트 및 독립 설치
소비자는 macOS arm64 헤드리스 검사에서 통과했다. 실제 창·GPU와 다른 운영체제는
검사하지 않았다. 입력이 같고 아이콘 공급자 리비전이 같으면 화면을 다시 갱신하지 않는다.
명시적 갱신 중 공급자 리비전이 바뀌면 안정된 값을 제한된 횟수 내에서 다시 확인하며,
실패하면 기존 설정을 유지한다. 재진입과 퇴역 시 오래된 요청은 적용하지 않고 자원을 해제한다.
스타일은 입력 준비 시 계산해 크기 변경 중 반복 생성하지 않는다.

`iiGUI/AlertPresentation.h`는 아이콘 기하, 제목·설명 표현과 액션 입력 구성을
담당한다. 보이지 않는 액션도 세 슬롯 안에서 준비할 수 있으며 범위를 벗어난
인덱스는 거부한다. Core 단독 바인딩과 macOS arm64 독립 설치 소비자·생성 및
호스트 검사는 창 없이 통과했다.

기본 구분선 두께는 0이다. 양수로 설정하면 두 액션과 단일 액션에서는 콘텐츠의
좌우 여백에 맞추고, 세 액션에서는 카드의 전체 폭을 사용한다. 44px 아이콘과 17px 제목,
26px로 측정된 두 줄 설명을 넣으면 두 액션은 256×177px, 세 액션은 256×257px이다.

---
수정: Codex (GPT-6) · 2026-12-31 09:59 KST · 앱 아이콘 기본값과 반응형 이미지 인자, 공통 패널과 축소된 Alert 기하 반영

## 작성·변경 기록

- 변경: Codex | 2026-12-31T09:59:10+09:00 | 앱 아이콘 기본값과 반응형 이미지 인자, 공통 패널과 축소된 Alert 기하 반영.

---
수정: Codex (GPT-6) · 2026-12-31 11:02 KST · Alert 기본 폭과 여백 축소, 작은 창의 높이 제한과 스크롤 동작 기록

- 변경: Codex | 2026-12-31T11:02:02+09:00 | Alert 기본 폭과 여백 축소, 작은 창의 높이 제한과 스크롤 동작 기록.
