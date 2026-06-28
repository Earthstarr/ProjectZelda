# ProjectZelda

## 📖 개요
2D 탑다운 액션 RPG. **C++ / WinAPI / GDI**로 게임 루프·렌더링·충돌·리소스 관리를 구현했습니다. 12개 스테이지를 돌며 몬스터를 처치해 성장하고, 다양한 스킬로 최종 보스까지 공략하는 것이 핵심 루프입니다.

- **장르**: 2D 탑다운 액션 RPG
- **개발**: 개인(솔로) 프로젝트
- **기간**: 2025.11.27 ~ 2025.12.09 (2주)
- **플랫폼**: Windows (x64)

## 🛠 기술 스택
| 분류 | 사용 기술 |
|---|---|
| 언어 | C++20 |
| 그래픽 | Win32 GDI (더블 버퍼링, `BitBlt` / `TransparentBlt`) |
| 사운드 | DirectSound (`dsound`, `winmm`) |
| 빌드 | Visual Studio 2022 (v143 toolset) |

## ✨ 주요 기능
- 매니저 싱글톤 구조 (Time / Scene / Input / Resource / Sound / Collision)
- Scene → Actor → Component 객체 구조 + 레이어 기반 렌더링
- GDI 더블 버퍼링, 컬러키 투명 처리, Flipbook 스프라이트 애니메이션

**게임플레이**
- 그리드(타일) 기반 이동 + 타일맵 통행 판정(`CanGo`)
- **A\* 길찾기 몬스터 AI** (경로 실패 시 최근접 셀 fallback)
- 보스 패턴 — 스네이크(스핀 공격) / 옥토퍼스(먹물 장판)
- 스킬: Wave · FireBall · ChainLightning · BlackHole · 궁극기(HolySpear) · 텔레포트
- 무기 전환(검 / 활 / 스태프), 화살 등 투사체

**콘텐츠 / 난이도**
- 데이터 기반 몬스터 스폰 규칙 + 스테이지별 난이도 스케일링(`ApplyStageMultiplier`)
- 속성 맵 디버프 (화염 / 빙결 / 독)
- 스탯 · 크리티컬 · 레벨 · 경험치 성장
- **멀티 엔딩 / 회차 시스템** (특정 조건 달성 시 진엔딩 해금)

**연출 / UI**
- 슬로우 모션(deltaTime 제어), 그레이스케일 왜곡 포스트 이펙트
- StatusUI(HP/MP) · InfoUI(능력 계보) · MessageUI(대화) · 데미지 텍스트

## 🎮 조작법
| 키 | 동작 |
|---|---|
| 방향키 | 이동 |
| `A` | 칼 휘두르기 |
| `S` | 활 사용 |
| `Space` | 텔레포트 |
| `I` | 능력 계보 열람 |
| `[ ]` | (스킬/스태프 키 — 확인 후 추가) |

## 📁 프로젝트 구조
```
Week10/
├─ 01_Manager/     # Time/Scene/Input/Resource/Sound/Collision 매니저
├─ 02_Scene/       # DevScene, MainMenu, Ending, Edit
├─ 03_Object/      # Actor·GameObject·Flipbook 등 객체
│   ├─ Creature/Monster/   # 몬스터·보스 AI
│   ├─ Skill/{Projectile, Spear}/
│   ├─ Effect/  Item/
├─ 04_Resource/    # Texture/Sprite/Flipbook/Sound
├─ 05_Component/   # Camera, Collider
├─ 06_UI/          # HUD·대화·데미지 텍스트
└─ 99_Common/      # 공용 헤더(Types/Enums/Utils)
```

## 💡 기술적으로 신경 쓴 부분
- **A\* 길찾기 직접 구현** — `F = G + H` 휴리스틱, 우선순위 큐, 다수 몬스터 성능을 위한 탐색 주기·깊이 제한
- **댕글링 포인터 해결** — 연쇄 스킬(ChainLightning)이 들고 있던 대상이 사망할 때의 크래시를 유효성 검사·지연 삭제로 해결
- **프레임 독립성** — 모든 시간 의존 로직에 `deltaTime` 적용, 슬로우 모션도 이를 응용해 구현
- **GDI 리소스 관리** — 펜/DC 누수 방지(정적 재사용), `_CrtDumpMemoryLeaks`로 메모리 누수 점검
