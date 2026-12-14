Engineering & AI Architecture Portfolio

#Azure-AKS #Kubernetes #Docker #Microservices #Azure-OpenAI #C++ #Python #NPU-Porting #Context-Engineering #Data-Augmentation #AI-Governance

- 소형 언어 모델(SLM) 데이터 파이프라인
- C++ 및 상용 Solver를 이용한 수리 모델링
- 웹 시연 프로토타입
- NPU Simulator를 위한 포팅
- C 기반의 시스템 아키텍처 구현

  등을 직접 설계하고 구현한 수제 코드 아카이브입니다.
(모든 코드는 작성 당시의 원본 스타일과 로직을 별도 리팩토링 없이 그대로 보존하였습니다.)

디렉터리 안내


폴더명	주요 언어 / 도구	핵심 구현 내용 및 특징
1. sampler (NL2Script 데이터 증폭기)
	Python	목표지향적 담화 수렴 현상을 추상화한 SLM 학습용 합성 데이터 자동 생성 및 증폭 파이프라인 프로토타입 (2019)
2. ILP (Gurobi 멀티코어 스케줄러)
	C++, Gurobi	멀티코어 DNN 스케줄링 최적화를 위한 C++ ILP 솔버 연동 엔진 (main0814.cpp 메모리 자원 해제 반영), 정보과학회 포스터, GA 성능 비교 벤치마크
3. Django (시연 데모 웹 프로토타입)
	Python (Django)	음성·자연어 기반 스크립트 제어 관련 연구 시연을 위해 단독 구축한 Django 웹 인터페이스 프로토타입 (민감 정보 제거 완료)
4. MIDAP (NPU 모델 및 ONNX 분석)
	Python, Excel	NPU 시뮬레이터 검증용 SqueezeNet Fire Layer 단독 구현, 공용 테스트 연동(test.py), ONNX 오퍼레이터 호환성 분석 및 매뉴얼 보완 기록
5. Architecture (Y86-64 구현 과제)
	C, Y86-64 Assembly	커스텀 부동소수점(TinyFP) 연산자 구현, Y86-64 어셈블리 이미지 처리 및 SEQ / PIPE CPU 시뮬레이터 제어 로직 개선


추가자료 (Cloud & Microservices)

https://github.com/jongwooc/azure_test

최근 서버 엔지니어 포지션을 준비하며 직접 구축·배포해 본 Docker 및 Kubernetes 기반 마이크로서비스 포트폴리오입니다.

• 기반 아키텍처: Microsoft Azure AKS Store Demo (Polyglot Microservices, RabbitMQ, DocumentDB, Azure OpenAI 연동)
