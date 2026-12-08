#! /bin/bash

source ${GITHUB_WORKSPACE}/.github/jobs/bash_functions.sh

DOCKERHUB_TAG=met-sonarqube-gha

DOCKERFILE_PATH=${GITHUB_WORKSPACE}/internal/scripts/docker/Dockerfile.sonarqube

SONARQUBE_LOGFILE=${GITHUB_WORKSPACE}/sonarqube_build.log

#
# Define the $SONAR_REFERENCE_BRANCH as the
#   - Target of any requests
#   - Manual setting for workflow dispatch
#   - Source branch for any pushes (e.g. develop)
#
unset SONAR_PULLREQUEST_KEY
if [[ "${GITHUB_EVENT_NAME}" == "pull_request" ]]; then
  export SONAR_REFERENCE_BRANCH=${GITHUB_BASE_REF}
  if [[ -z "${PULL_REQUEST_NUMBER}" ]]; then
    echo "ERROR: ${0} -> \$PULL_REQUEST_NUMBER required for pull_request events!" >&2
    exit 1
  fi
  export SONAR_PULLREQUEST_KEY=${PULL_REQUEST_NUMBER}
elif [[ "${GITHUB_EVENT_NAME}" == "workflow_dispatch" ]]; then
  export SONAR_REFERENCE_BRANCH=${WD_REFERENCE_BRANCH}
else
  export SONAR_REFERENCE_BRANCH=${SOURCE_BRANCH}
fi

if [[ -z "${SONAR_TOKEN}" ]]; then
  echo "ERROR: ${0} -> \$SONAR_TOKEN not defined!" >&2
  exit 1
fi

echo SONAR_REFERENCE_BRANCH=${SONAR_REFERENCE_BRANCH}
echo SONAR_PULLREQUEST_KEY=${SONAR_PULLREQUEST_KEY}

if ! time_command -l "${SONARQUBE_LOGFILE}" docker build -t ${DOCKERHUB_TAG} \
    --build-arg MET_BASE_REPO \
    --build-arg MET_BASE_TAG \
    --build-arg SOURCE_BRANCH \
    --build-arg SONAR_SCANNER_VERSION \
    --build-arg SONAR_HOST_URL \
    --secret id=SONAR_TOKEN,env=SONAR_TOKEN \
    --build-arg SONAR_REFERENCE_BRANCH \
    --build-arg SONAR_PULLREQUEST_KEY \
    -f $DOCKERFILE_PATH ${GITHUB_WORKSPACE}; then
  exit 1
fi

# Copy the .scannerwork directory from the image
id=$(docker create ${DOCKERHUB_TAG})
time_command mkdir -p /tmp/scannerwork
time_command docker cp $id:/met/.scannerwork/report-task.txt /tmp/scannerwork/report-task.txt
docker rm -v $id

# Copy report-task.txt into the logs directory so it is included in the
# logs_sonarqube artifact uploaded by the workflow
cp /tmp/scannerwork/report-task.txt ${RUNNER_WORKSPACE}/logs/report-task.txt
