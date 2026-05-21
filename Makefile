.PHONY: app-build app-test ci docker-build yocto-dryrun yocto-build clean

app-build:
	cmake -S app -B build-app -G Ninja
	cmake --build build-app

app-test: app-build
	ctest --test-dir build-app --output-on-failure

ci:
	./ci/pipeline.sh

docker-build:
	docker build -t secureedge-yocto -f docker/Dockerfile .

yocto-dryrun:
	./scripts/build-image.sh --dry-run

yocto-build:
	./scripts/build-image.sh

clean:
	rm -rf build-app
