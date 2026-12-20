# Development notes

## Build

```bash
cd ~/ros2_ws/src
git clone -b lyrical https://github.com/tuw-robotics/tuw_common.git
cd ~/ros2_ws
rosdep install --from-paths src --ignore-src -y
colcon build --packages-up-to tuw_common   # all packages, tuw_common is the metapackage
```

## Branches

| Branch | Use |
|---|---|
| `lyrical`, `rolling` | release branches, released with bloom for the ROS 2 distribution of the same name |
| `lyrical-devel`, `rolling-devel` | development; changes are made here and then merged into the release branches |

## Origin of the packages

The packages were copied without git history from the former repositories (2026-12-20):

| Folder | Source | Commit |
|---|---|---|
| `tuw_geometry/` | [tuw_geometry](https://github.com/tuw-robotics/tuw_geometry) branch `lyrical` | `66f5249` (2026-08-13), contains `ros2` and `ros2-devel` |
| `tuw_msgs/` | [tuw_msgs](https://github.com/tuw-robotics/tuw_msgs) branch `ros2` | `ff4d1fe` (2026-11-19), released 0.2.6 plus dependency fixes |

Not copied: 3 commits of `tuw_msgs` `ros2-devel` that are not in `ros2` (`66688af` line2 added, `a349b46` files
renamed, `d31cbd3` optional supportpoints): new messages `Line2d`, `Line2dWithCovariance`,
`Line2dWithCovarianceArray` and a changed `LineSegment.msg`. They merge without conflicts.

## Open points before the first release

- Copy `tuw_rviz_plugins`; check Qt: lyrical rviz is Qt6, a Qt5 plugin builds but does not load.
- Metapackage `tuw_common` depending on all packages.
- One common version for all packages (bloom aborts otherwise) and a `CHANGELOG.rst` in each package.
- `<license>BSD</license>` in 9 `tuw_msgs` packages is no SPDX identifier: use `BSD-3-Clause`.
- `tuw_geometry`: `gtest_vendor` is a `<depend>` but only needed for the tests.
- Package descriptions: the rviz plugin packages have "TODO: Package description".
