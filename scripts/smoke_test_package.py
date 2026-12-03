#!/usr/bin/env python3

import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import tomllib


ROOT = Path(__file__).resolve().parents[1]


def run(*command: str, cwd: Path = ROOT) -> None:
    subprocess.run(command, cwd=cwd, check=True)


def smoke_test(destination: Path, dependency: str, version: str) -> None:
    shutil.copytree(ROOT / "tests" / "downstream", destination, ignore=shutil.ignore_patterns("target", "mcpp.lock"))
    manifest = destination / "mcpp.toml"
    manifest.write_text(
        manifest.read_text(encoding="utf-8").replace('{ path = "../.." }', dependency),
        encoding="utf-8",
    )
    run("mcpp", "run", "--cache", "off", "--", version, cwd=destination)


def main() -> None:
    commit = subprocess.check_output(("git", "rev-parse", "HEAD"), cwd=ROOT, text=True).strip()
    with (ROOT / "mcpp.toml").open("rb") as manifest:
        version = tomllib.load(manifest)["package"]["version"]
    tag = f"v{version}"

    with tempfile.TemporaryDirectory(prefix="cpp-core-smoke-") as temporary:
        directory = Path(temporary)
        tagged_repo = directory / "tagged"
        run("git", "clone", "--quiet", "--no-tags", "--no-checkout", str(ROOT), str(tagged_repo))
        run("git", "tag", tag, commit, cwd=tagged_repo)
        git_dependency = f'{{ git = {json.dumps(tagged_repo.as_uri())}, tag = {json.dumps(tag)} }}'
        print(f"Building downstream fixture from Git tag {tag}", flush=True)
        smoke_test(directory / "git-consumer", git_dependency, version)

        source = directory / "source"
        source.mkdir()
        archive = directory / "source.tar"
        run("git", "archive", "--format=tar", "--output", str(archive), commit)
        shutil.unpack_archive(archive, source)
        print("Building downstream fixture from the source archive", flush=True)
        smoke_test(directory / "archive-consumer", '{ path = "../source" }', version)


if __name__ == "__main__":
    main()
