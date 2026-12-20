# Development notes

## Idea

`tuw_common` bundles the common packages of TU Wien Robotics in **one** repository with **one** release, instead of
three separate repositories:

| Former repository | Indexed in rosdistro (2026-12) | Release repository |
|---|---|---|
| [tuw_geometry](https://github.com/tuw-robotics/tuw_geometry) | humble, jazzy, lyrical, rolling (0.1.4) | `ros2-gbp/tuw_geometry-release` |
| [tuw_msgs](https://github.com/tuw-robotics/tuw_msgs) | humble, jazzy, lyrical, rolling (0.2.6) | `ros2-gbp/tuw_msgs-release` |
| [tuw_robotics](https://github.com/tuw-robotics/tuw_robotics), folder `tuw_rviz/` (`tuw_rviz_shapes`) | not released (tuw_robotics is doc/source only) | — |
| [tuw_rviz_plugins](https://github.com/tuw-robotics/tuw_rviz_plugins) (2024, superseded by `tuw_rviz_shapes`, not copied) | not indexed | `ros2-gbp/tuw_rviz_plugins-release` (unused) |

The rosdistro entry `tuw_common` (release repository `ros2-gbp/tuw_common-release`) replaces the entries
`tuw_geometry` and `tuw_msgs`, not only for the current distributions but **also backwards for the previous ROS 2
releases that are still active**: humble, jazzy, lyrical and rolling (kilted is end-of-life). For each of them
`tuw_common` gets its own branch pair (`<distro>` and `<distro>-devel`).

What this means:

- **Package names stay the same** (`tuw_geometry`, `tuw_msgs`, `tuw_object_msgs`, ...). Only the repository that
  releases them changes, so packages and users depending on them need no change.
- The version of every package must be **higher than the version released so far** (tuw_geometry 0.1.4,
  tuw_msgs 0.2.6), so that `apt upgrade` installs the new packages: one common version for all packages,
  e.g. 1.0.0.
- In each distribution, the bloom PR for `tuw_common` also removes the entries `tuw_geometry` and `tuw_msgs`
  (the same way as `marker_msgs` for tuw_marker), so no package is released from two repositories.
- The code must build on every distribution: e.g. RViz2 is Qt5 on humble and jazzy, but Qt6 on lyrical and
  rolling, so the rviz plugins need to support both (`find_package(Qt6 QUIET ...)` with Qt5 as fallback).
- After the first release in all distributions, the old repositories and their release repositories are archived.

## Build

```bash
cd ~/ros2_ws/src
git clone -b lyrical https://github.com/tuw-robotics/tuw_common.git
cd ~/ros2_ws
rosdep install --from-paths src --ignore-src -y
colcon build --packages-up-to tuw_common   # all packages, tuw_common is the metapackage
```

## Branches

Naming rules:

- **Release branch = name of the ROS 2 distribution** as it is used in the
  [rosdistro](https://github.com/ros/rosdistro) index (`index-v4.yaml`) and its folder (`<distro>/distribution.yaml`):
  `humble`, `jazzy`, `lyrical`, `rolling`. The rosdistro entry of `tuw_common` points to this branch for each
  distribution (`source` and `doc` version, and the bloom track with "Upstream Devel Branch").
- **Development branch = release branch + `-devel`**, only if one is used for that distribution:
  `humble-devel`, `jazzy-devel`, `lyrical-devel`, `rolling-devel`. Changes are made there, tested, and then merged
  into the release branch of the same distribution.
- No other names for distribution branches (no `ros2`, `master`, `main`): from the branch name alone it must be clear
  which ROS 2 distribution it builds for.

| Branch | Use |
|---|---|
| `humble`, `jazzy`, `lyrical`, `rolling` | release branches, indexed in rosdistro and released with bloom for the distribution of the same name |
| `humble-devel`, `jazzy-devel`, `lyrical-devel`, `rolling-devel` | optional development branches; merged into the release branch of the same distribution |

Only `lyrical-devel` exists so far; the other branches follow.

## Origin of the packages

The packages were copied without git history from the former repositories (2026-12-20):

| Folder | Source | Commit |
|---|---|---|
| `tuw_geometry/` | [tuw_geometry](https://github.com/tuw-robotics/tuw_geometry) branch `lyrical` | `66f5249` (2026-08-13), contains `ros2` and `ros2-devel` |
| `tuw_msgs/` | [tuw_msgs](https://github.com/tuw-robotics/tuw_msgs) branch `ros2` | `ff4d1fe` (2026-11-19), released 0.2.6 plus dependency fixes |
| `tuw_rviz/` | [tuw_robotics](https://github.com/tuw-robotics/tuw_robotics) branch `lyrical-devel`, folder `tuw_rviz/` | `805a718` (2026-12-20), package `tuw_rviz_shapes`; removed from tuw_robotics |

Not copied: 3 commits of `tuw_msgs` `ros2-devel` that are not in `ros2` (`66688af` line2 added, `a349b46` files
renamed, `d31cbd3` optional supportpoints): new messages `Line2d`, `Line2dWithCovariance`,
`Line2dWithCovarianceArray` and a changed `LineSegment.msg`. They merge without conflicts.

## Open points before the first release

- `tuw_rviz_shapes`: Qt6 support (it uses `find_package(Qt5 ...)` and `qtbase5-dev`; lyrical rviz is Qt6, the plugin
  builds but does not load); flake8 in `samples/PublishGraph.py`.
- Metapackage `tuw_common` depending on all packages.
- One common version for all packages (bloom aborts otherwise) and a `CHANGELOG.rst` in each package.
- `<license>BSD</license>` in 9 `tuw_msgs` packages is no SPDX identifier: use `BSD-3-Clause`.
- `tuw_geometry`: `gtest_vendor` is a `<depend>` but only needed for the tests.
