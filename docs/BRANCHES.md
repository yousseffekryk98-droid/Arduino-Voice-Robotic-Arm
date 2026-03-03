# Git Branches Guide

This document explains the branch structure and how to use different branches for your robotic arm project.

## Branch Overview

```
main (master)
│
├─ feat/voice-integration  (Feature Branch)
├─ test/servo-calibration  (Testing Branch)
└─ dev/stepper-base        (Development Branch)
```

---

## 🔵 main (Master Branch)

**Status:** ✅ **PRODUCTION READY**

### Purpose
- **Stable, tested code** ready for production
- Main voice-controlled robotic arm implementation
- Deploy from this branch

### What's Here
- `00_RoboticArm_VoiceControl_Main.ino` - Main stable version
- Tested pin configurations
- Safe servo limits (gripper 35°-180°)
- Complete documentation

### When to Use
- You want a working robotic arm NOW
- You want proven, tested code
- Production deployment
- Reference material

### How to Use
```bash
# Clone and use main branch (default)
git clone https://github.com/yourusername/robotic-arm.git
cd robotic-arm
# main branch is checked out by default

# Or explicitly switch to main
git checkout main
```

### Contributing to main
- Only merge tested, stable code
- Use pull requests from feature branches
- Require code review before merge
- Update version numbers

---

## 🟢 feat/voice-integration

**Status:** 🔄 **ACTIVE DEVELOPMENT**

### Purpose
- Develop **advanced voice features**
- Experiment with multi-command sequences
- Add new voice patterns and recognition modes
- Improve voice module integration

### What Should Be Here
- Multiple voice command sets (basic + advanced)
- Sequential command chaining (e.g., "PICK UP AND MOVE")
- Voice pattern variations
- Context-aware responses
- Enhanced error handling

### Example Features to Develop
```
- Combine commands: "PICK_AND_PLACE_LEFT"
- Multiple gripper positions: "CLOSE_LIGHT", "CLOSE_MEDIUM", "CLOSE_HARD"
- Arm movements: "REACH_FORWARD", "REACH_UP", "REACH_DOWN"
- Movement speeds: "SLOW_PICK", "FAST_MOVE", "GENTLE_GRASP"
```

### How to Use
```bash
# Create feature branch from main
git checkout main
git pull origin main
git checkout -b feat/voice-integration

# Make changes to voice features
# Test thoroughly
# Commit with clear messages

git add .
git commit -m "feat: Add multi-command voice sequences"
git push origin feat/voice-integration

# Create Pull Request on GitHub
# Follow code review process
# Merge to main when approved
```

### Merge Back to main When:
- ✅ All voice features tested
- ✅ Backward compatible with existing code
- ✅ Documentation updated
- ✅ No servo conflicts

---

## 🟡 test/servo-calibration

**Status:** 🧪 **TESTING PHASE**

### Purpose
- **Experiment with servo limits and calibration**
- Test gripper safety limits (35°-180°)
- Optimize PCA9685 PWM driver logic
- Performance benchmarking
- Mechanical fine-tuning

### What Should Be Here
- Gripper calibration scripts
- Servo limit testing utilities
- PWM frequency experiments
- Mechanical tolerance tests
- Performance metrics

### Example Experiments
```
- Test gripper closing force at different angles
- Find optimal PWM values for smooth movement
- Calibrate base servo synchronization
- Test servo response time
- Measure holding torque at limits
```

### How to Use
```bash
# Branch off from main for testing
git checkout main
git checkout -b test/servo-calibration

# Create test sketches in separate files
# Test/Calibration_GripperLimits.ino
# Test/Calibration_ServoResponse.ino
# Test/Calibration_PWMFrequency.ino

# Run experiments and take notes
# Document results in calibration_results.md

git add .
git commit -m "test: Calibrate gripper limits, found safe range 35-170°"
git push origin test/servo-calibration
```

### Findings to Document
```markdown
# Servo Calibration Results

## Gripper Limits
- Maximum safe close: 35°
- Maximum safe open: 180°
- Mechanical stop at: 5° and 185°

## Base Servo Synchronization
- base1 and base2 timing offset: ±0.5 servo units
- Optimal delay between writes: none

## Elbow Range
- Full down: 60°
- Full up: 120°
- Smooth operation: 60-120° range
```

### Merge Back to main When:
- ✅ Calibration complete and documented
- ✅ Safe operating ranges established
- ✅ No code breaks existing functionality

---

## 🔴 dev/stepper-base

**Status:** 🔄 **ACTIVE DEVELOPMENT**

### Purpose
- **Develop stepper motor base rotation**
- Integrate stepper control with servo arm
- Synchronize base rotation with arm movements
- Optimize rotation sequences

### What Should Be Here
- Stepper motor control code
- Synchronized servo-stepper movements
- Base rotation algorithms
- Integration testing code

### Example Features to Develop
```
- Smooth base rotation while arm moves
- Multi-rotation sequences
- Speed control for base
- Position tracking for base angle
- Safe reset procedures
```

### How to Use
```bash
# Branch off from Project 04 (Stepper Control)
git checkout main
git checkout -b dev/stepper-base

# Copy or reference stepper code
# Create integration layer for:
# - Stepper motor control
# - Synchronization with arm movement
# - Combined motion planning

git add .
git commit -m "dev: Add stepper motor integration with arm servos"
git push origin dev/stepper-base
```

### Integration Checklist
- [ ] Stepper motor rotates smoothly
- [ ] Synchronized with arm servo movements
- [ ] Speed control working
- [ ] Emergency stop implemented
- [ ] Position tracking accurate
- [ ] Safe homing procedure
- [ ] No servo power issues

### Merge Back to main When:
- ✅ Full stepper-servo integration tested
- ✅ Safe operation verified
- ✅ Documentation complete
- ✅ No conflicts with voice control

---

## Workflow: Creating a New Feature

### Step 1: Start from main
```bash
git checkout main
git pull origin main
```

### Step 2: Create feature branch
```bash
# Branch naming convention:
# feat/  = new feature
# test/  = testing/calibration
# dev/   = development
# fix/   = bug fix
# docs/  = documentation

git checkout -b feat/your-feature-name
```

### Step 3: Make changes
```bash
# Edit files
# Create new sketches
# Update documentation

git add .
git commit -m "feat: description of what you added"
```

### Step 4: Push to GitHub
```bash
git push origin feat/your-feature-name
```

### Step 5: Create Pull Request
- Go to GitHub repository
- Click "Compare & pull request"
- Write description
- Request review
- Merge when approved

```bash
git checkout main
git pull origin main
```

---

## Best Practices

### Commit Messages
✅ **Good:**
```
feat: Add voice command for pick-and-place sequence
fix: Correct servo pin configuration for gripper
test: Calibrate gripper limits, document results
docs: Update voice command documentation
```

❌ **Bad:**
```
fixed stuff
update code
changes
test123
```

### Branch Naming
✅ **Good:** `feat/voice-sequences`, `test/servo-calibration`, `dev/stepper-base`  
❌ **Bad:** `new-feature`, `testing`, `development-1`

### Before Merging to main
- [ ] All code tested on hardware
- [ ] No serial errors
- [ ] Documentation updated
- [ ] Backward compatible
- [ ] Code is clean and commented

---

## Pulling Updates from main

If main branch is updated while you're working on a feature:

```bash
# Fetch latest main
git fetch origin main

# Rebase your branch on latest main
git rebase origin/main

# If conflicts occur, resolve them:
# 1. Edit conflicted files
# 2. git add .
# 3. git rebase --continue
```

---

## Troubleshooting Branches

### "Detached HEAD" state
```bash
git checkout main
git pull origin main
```

### Undo last commit
```bash
git reset HEAD~1
```

### Delete a branch
```bash
git branch -d feat/branch-name
```

### See all branches
```bash
git branch -a
```

---

## Example: Adding Voice Feature

### Scenario: You want to add a "RELEASE" voice command

```bash
# 1. Start from main
git checkout main
git pull origin main

# 2. Create feature branch
git checkout -b feat/voice-release-command

# 3. Edit the main sketch
# Modify: 00_RoboticArm_VoiceControl_Main.ino
# Add case 7: RELEASE command
# Update documentation

# 4. Test on hardware
# Upload sketch, train command 7, test

# 5. Commit changes
git add .
git commit -m "feat: Add RELEASE voice command (index 7)"
git commit -m "docs: Update voice command list to include RELEASE"

# 6. Push to GitHub
git push origin feat/voice-release-command

# 7. Create pull request on GitHub
# Go to repository > Pull Requests > New PR
# Select: feat/voice-release-command → main

# 8. After review and approval
# Click "Merge Pull Request" on GitHub

# 9. Update your local main
git checkout main
git pull origin main
```

---

## Summary

| Branch | Purpose | Status | Use When |
|--------|---------|--------|----------|
| **main** | Stable production code | ✅ Ready | Deploy or reference |
| **feat/voice-integration** | Advanced voice features | 🔄 Dev | Developing new voice commands |
| **test/servo-calibration** | Servo testing & tuning | 🧪 Test | Calibrating hardware |
| **dev/stepper-base** | Stepper motor integration | 🔄 Dev | Adding base rotation |

---

**Questions?** Check the [main README](../../README.md) or individual sketch documentation.
