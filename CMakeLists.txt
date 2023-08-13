cmake_minimum_required(VERSION 3.10)

project(skf_engine VERSION 1.0)

add_library(skf_engine SHARED skf.c skf_loader.c)

