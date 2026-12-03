# LVUI-Svelte 작업 지침

이 디렉터리는 Svelte 5용 시각 컴포넌트 패키지이다. 네이티브 LVUI 컴파일러와
런타임, iiGUI, Qt, WebAssembly, 라우팅 또는 앱 상태 관리에 의존시키지 않는다.
브라우저의 HTML 요소와 각 컴포넌트가 소유하는 시각 상태는 사용할 수 있다.
현재 패키지는 로컬 전용이며 `package.json`의 `private` 값을 유지한다.

공개 태그 집합은 `tests/legacy-tags.json`과 같다. 기존 태그를 다른 기능으로
대체하거나 임의의 테마·모션 전역 API를 추가하지 않는다. 이름의 호환성은 모든
과거 속성 또는 이벤트가 호환된다는 뜻이 아니다. `LvrsThemeProvider`는 이름을
보존하는 컨테이너이다.

`../catalog/lvui-style-tokens.json`이 디자인 값의 원본이며 `npm run tokens`로
생성물을 갱신한다. 소비 패키지는 생성된 CSS와 색상 입력 기본값만 포함한다.
컴포넌트나 토큰 변경 시 [계약](docs/Contract.md)과 JSON 문서, 자동 테스트를 함께
갱신하고 `npm test`, `npm run check`, `npm run build`를 실행한다. 생성물은 이
패키지의 `build/`에 둔다. 실제 브라우저·수동 GUI 검증은 별도 요청이 있을 때만
수행한다. 기존 코드와 SVG의 출처·라이선스는 `NOTICE.md`와 `LICENSE`를 보존한다.

문서 색인은 [docs/agent-index.json](docs/agent-index.json)이다. Markdown이 원문이며
JSON에는 원문의 SHA-256과 각 블록의 줄 범위를 기록한다.

실제 브라우저 시각 검증의 재현 방법과 확인 범위는 [시각 검증 기록](docs/VisualAudit.md)을
따른다. 디자인 자산은 `resources/design-assets/`에 두고 `src/design-assets`에서 연결하며,
배포 빌드가 이를 포함해야 한다. 갤러리와 검증용 이미지는 `resources/visual-audit/`에 둔다.
