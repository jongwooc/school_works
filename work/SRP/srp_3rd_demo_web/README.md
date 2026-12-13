Prerequisite
- django-sslserver (pip3 install django-sslserver)

1. Check sslserver as an app in live_demp/settings.py first

2. Run server
> python3 manage.py runsslserver 0:XXXX --certificate sslkey/server-rootca.crt --key sslkey/server.key


20261213에 추가
sslkey폴더 삭제
setting 비밀키 삭제
외부 연구원의 테스트 엔진이 담긴 test 폴더 삭제

프로젝트 개요 : 외부 연구원의 프로젝트의 빠른 시연을 위한 quick-prototyping 웹 인터페이스 초안
본인 업무 개요 : Django 기반 웹 구현. url.py, view.py 로직 등. 
외부 연구원 업무 개요 : 백엔드 내부와 테스트 엔진은 외부 연구원이 개발. 해당 개발 내용은 본인의 개발 내용이 아니라 삭제함.

추가사항 : srp_web.txt는 실제 개발 당시 업무 보고용 자료였음. 이후 자연어로부터 SoPiot 스크립트 언어로의 변환 기술(sampler directory)의 최종 과제인 음성 언어로부터 스크립트 언어로의 변환을 하기 위한 예비 연구였음.
