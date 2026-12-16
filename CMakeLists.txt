cmake_minimum_required(VERSION 4.5)
project(app)
find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(
	app 
	tests/tests.h
	main.c
	Button.c 
	Label.c
	View.c
	utils.c
	math.c
)
target_link_libraries(app PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
